#include "Scheduler.h"
#include <chrono>
#include <iomanip>
#include <iostream>
#include <sstream>

Scheduler::Scheduler(const SystemConfig &config)
    : config(config), cores(config.numCPU, nullptr) {}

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

      // 2. Dispatch ready processes to idle cores (across ALL numCPU cores)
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
      std::this_thread::sleep_for(std::chrono::milliseconds(TICK_MS));
      continue;
    }

    // One instruction every EXEC_MS, plus delay-per-exec ticks (outside lock)
    long long waitMs =
        EXEC_MS + static_cast<long long>(config.delayPerExec) * TICK_MS;
    std::this_thread::sleep_for(std::chrono::milliseconds(waitMs));

    if (!running)
      break;

    // Execute instruction
    p->executeNext(coreId, cpuCycles.load());
    p->quantumUsed++;

    // Process state transition under lock
    {
      std::lock_guard<std::mutex> lock(mtx);
      if (p->state == ProcessState::WAITING) {
        // Relinquished CPU core due to SLEEP instruction
        waitingQueue.push_back(p);
        cores[coreId] = nullptr;
      } else if (p->isFinished()) {
        p->state = ProcessState::FINISHED;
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

        auto newProc = Process::createRandomProcess(
            currentId, procName, config.minIns, config.maxIns);
        if (newProc != nullptr) {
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
