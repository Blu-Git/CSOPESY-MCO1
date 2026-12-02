#include "Scheduler.h"
#include "MemoryManager.h"
#include <chrono>
#include <iomanip>
#include <iostream>
#include <random>
#include <sstream>

uint32_t Scheduler::randomPow2Between(uint32_t lo, uint32_t hi) {
  // Pre-implemented helper for Role 3:
  // Selects a random power-of-2 between [lo, hi] inclusive.
  if (lo >= hi)
    return lo;
  std::vector<uint32_t> candidates;
  for (uint64_t v = lo; v <= hi; v <<= 1) {
    candidates.push_back(static_cast<uint32_t>(v));
  }
  if (candidates.empty())
    return lo;
  static std::mt19937 rng(std::random_device{}());
  std::uniform_int_distribution<size_t> dist(0, candidates.size() - 1);
  return candidates[dist(rng)];
}

Scheduler::Scheduler(const SystemConfig &config, MemoryManager *memManager)
    : config(config), memManager(memManager), cores(config.numCPU, nullptr) {}

Scheduler::~Scheduler() { stop(); }

void Scheduler::start() {
  if (running)
    return;
  running = true;

  schedulerThread = std::thread(&Scheduler::schedulerLoop, this);

  workers.reserve(config.numCPU);
  for (int i = 0; i < config.numCPU; i++) {
    workers.emplace_back(&Scheduler::coreWorker, this, i);
  }

  batchThread = std::thread(&Scheduler::batchLoop, this);
}

void Scheduler::stop() {
  if (!running)
    return;
  running = false;
  batchGenerating = false;

  if (schedulerThread.joinable()) {
    schedulerThread.join();
  }
  for (auto &w : workers) {
    if (w.joinable()) {
      w.join();
    }
  }
  workers.clear();

  if (batchThread.joinable()) {
    batchThread.join();
  }
}

void Scheduler::addProcess(std::shared_ptr<Process> proc) {
  if (!proc)
    return;
  std::lock_guard<std::mutex> lock(mtx);
  if (proc->state == ProcessState::WAITING) {
    waitingQueue.push_back(proc);
  } else {
    readyQueue.push_back(proc);
  }
  allProcesses.push_back(proc);
}

std::shared_ptr<Process> Scheduler::findProcess(const std::string &name) {
  std::lock_guard<std::mutex> lock(mtx);
  for (const auto &p : allProcesses) {
    if (p->name == name) {
      return p;
    }
  }
  return nullptr;
}

int Scheduler::nextPid() {
  std::lock_guard<std::mutex> lock(mtx);
  return ++processCounter;
}

void Scheduler::startBatch() { batchGenerating = true; }

void Scheduler::stopBatch() { batchGenerating = false; }

bool Scheduler::isBatchRunning() const { return batchGenerating; }

int Scheduler::getActiveCoreCount() {
  std::lock_guard<std::mutex> lock(mtx);
  int active = 0;
  for (const auto &c : cores) {
    if (c != nullptr)
      active++;
  }
  return active;
}

int Scheduler::getTotalCoreCount() const { return config.numCPU; }

int Scheduler::getReadyQueueSize() {
  std::lock_guard<std::mutex> lock(mtx);
  return static_cast<int>(readyQueue.size());
}

int Scheduler::getWaitingQueueSize() {
  std::lock_guard<std::mutex> lock(mtx);
  return static_cast<int>(waitingQueue.size());
}

std::vector<std::shared_ptr<Process>> Scheduler::getFinishedProcesses() {
  std::lock_guard<std::mutex> lock(mtx);
  return finishedList;
}

std::vector<std::shared_ptr<Process>> Scheduler::getRunningProcesses() {
  std::lock_guard<std::mutex> lock(mtx);
  std::vector<std::shared_ptr<Process>> result;
  for (const auto &c : cores) {
    if (c != nullptr) {
      result.push_back(c);
    }
  }
  return result;
}

void Scheduler::schedulerLoop() {
  // MCO1 Core Scheduling Loop
  while (running) {
    {
      std::lock_guard<std::mutex> lock(mtx);
      cpuCycles++;

      // 1. Advance sleeping processes in waiting queue
      for (auto it = waitingQueue.begin(); it != waitingQueue.end();) {
        auto &p = *it;
        p->sleepTicksRemaining--;
        if (p->sleepTicksRemaining <= 0) {
          p->state = ProcessState::READY;
          readyQueue.push_back(p);
          it = waitingQueue.erase(it);
        } else {
          ++it;
        }
      }

      // 2. Dispatch ready processes to idle cores across all numCPU cores
      for (int i = 0; i < config.numCPU; i++) {
        if (cores[i] == nullptr && !readyQueue.empty()) {
          auto p = readyQueue.front();
          readyQueue.pop_front();
          p->coreId = i;
          p->state = ProcessState::RUNNING;
          p->quantumUsed = 0;
          cores[i] = p;
        }
      }
    }

    std::this_thread::sleep_for(std::chrono::milliseconds(TICK_MS));
  }
}

void Scheduler::coreWorker(int coreId) {
  while (running) {
    std::shared_ptr<Process> p = nullptr;
    {
      std::lock_guard<std::mutex> lock(mtx);
      p = cores[coreId];
    }

    if (p == nullptr) {
      idleCpuTicks.fetch_add(1);
      std::this_thread::sleep_for(std::chrono::milliseconds(TICK_MS));
      continue;
    }

    activeCpuTicks.fetch_add(1);

    // Wait 1 tick per instruction, plus delay-per-exec (outside lock)
    int delayTicks = 1 + static_cast<int>(config.delayPerExec);
    std::this_thread::sleep_for(
        std::chrono::milliseconds(delayTicks * TICK_MS));

    if (!running)
      break;

    // Demand Paging & Memory Access Validation (MO2)
    if (memManager != nullptr) {
      int curIdx = p->counter.load();
      int pageNum = 0; // Default: Page 0 for symbol table / standard instructions
      bool isWrite = false;
      bool hasTargetAddr = false;
      uint32_t targetAddr = 0;

      if (curIdx < static_cast<int>(p->commands.size())) {
        auto &cmd = p->commands[curIdx];
        if (auto readCmd = std::dynamic_pointer_cast<ReadCommand>(cmd)) {
          targetAddr = readCmd->getAddress();
          pageNum = static_cast<int>(targetAddr / config.memPerFrame);
          isWrite = false;
          hasTargetAddr = true;
        } else if (auto writeCmd = std::dynamic_pointer_cast<WriteCommand>(cmd)) {
          targetAddr = writeCmd->getAddress();
          pageNum = static_cast<int>(targetAddr / config.memPerFrame);
          isWrite = true;
          hasTargetAddr = true;
        }
      }

      // If instruction references an address outside process virtual memory, trigger violation immediately
      if (hasTargetAddr && !p->isAddressValid(targetAddr)) {
        p->triggerViolation(targetAddr);
      } else {
        // Page fault handling loop: restart instruction until page is resident in physical memory
        while (running && !memManager->accessPage(p->pid, pageNum, isWrite, cpuCycles.load())) {
          std::this_thread::sleep_for(std::chrono::milliseconds(1));
        }
      }
    }

    // Execute instruction
    p->executeNext(coreId, cpuCycles.load());
    p->quantumUsed++;

    // Process state transition under lock
    {
      std::lock_guard<std::mutex> lock(mtx);

      // Handle memory access violation termination
      if (p->hasMemoryViolation) {
        p->state = ProcessState::FINISHED;
        p->coreId = -1;
        if (memManager) {
          memManager->deallocateProcess(p->pid);
        }
        cores[coreId] = nullptr;
        finishedList.push_back(p);
        continue;
      }

      if (p->state == ProcessState::WAITING) {
        // Relinquished CPU core due to SLEEP instruction
        p->coreId = -1;
        waitingQueue.push_back(p);
        cores[coreId] = nullptr;
      } else if (p->isFinished()) {
        p->state = ProcessState::FINISHED;
        p->coreId = -1;
        if (memManager) {
          memManager->deallocateProcess(p->pid);
        }
        finishedList.push_back(p);
        cores[coreId] = nullptr;
      } else if (config.scheduler == "rr" &&
                 p->quantumUsed >= static_cast<int>(config.quantumCycles)) {
        // Round Robin: quantum expired, preempt to ready queue
        p->state = ProcessState::READY;
        p->coreId = -1;
        p->quantumUsed = 0;
        readyQueue.push_back(p);
        cores[coreId] = nullptr;
      }

      // Refill the freed core now instead of waiting for the next tick
      if (cores[coreId] == nullptr && !readyQueue.empty()) {
        auto next = readyQueue.front();
        readyQueue.pop_front();
        next->coreId = coreId;
        next->state = ProcessState::RUNNING;
        next->quantumUsed = 0;
        cores[coreId] = next;
      }
    }
  }
}

void Scheduler::batchLoop() {
  uint64_t lastCycle = 0;
  while (running) {
    if (batchGenerating) {
      uint64_t currentCycle = cpuCycles.load();
      if (currentCycle - lastCycle >= config.batchProcessFreq) {
        lastCycle = currentCycle;

        int currentId = 0;
        std::string procName;
        {
          std::lock_guard<std::mutex> lock(mtx);
          while (true) {
            batchNameCounter++;
            std::ostringstream oss;
            oss << "p" << std::setw(2) << std::setfill('0') << batchNameCounter;
            std::string candidate = oss.str();

            // Skip names already taken by manual processes (screen -s)
            bool taken = false;
            for (const auto &proc : allProcesses) {
              if (proc->name == candidate) {
                taken = true;
                break;
              }
            }
            if (!taken) {
              currentId = ++processCounter;
              procName = candidate;
              break;
            }
          }
        }

        // Power-of-2 memory size in [minMemPerProc, maxMemPerProc] (Role 3)
        uint32_t memSize =
            randomPow2Between(config.minMemPerProc, config.maxMemPerProc);

        auto newProc = Process::createRandomProcess(
            currentId, procName, config.minIns, config.maxIns, memSize);
        if (newProc != nullptr) {
          if (memManager != nullptr) {
            memManager->allocateProcess(newProc->pid, memSize);
          }
          addProcess(newProc);
        }
      }
      std::this_thread::sleep_for(std::chrono::milliseconds(TICK_MS));
    } else {
      lastCycle = cpuCycles.load();
      std::this_thread::sleep_for(std::chrono::milliseconds(TICK_MS * 2));
    }
  }
}
