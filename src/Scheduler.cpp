#include "Scheduler.h"
#include <chrono>
#include <iomanip>
#include <sstream>
#include <iostream>

// ============================================================
// Scheduler.cpp  —  Role 3 (+ batchLoop: Role 4)
// ============================================================
// Pre-implemented: constructor, destructor, startBatch/stopBatch,
//   isBatchRunning, getTotalCoreCount, getReadyQueueSize,
//   getWaitingQueueSize, getFinishedProcesses.
//
// TODO stubs: start, stop, addProcess, findProcess,
//   getActiveCoreCount, getRunningProcesses,
//   schedulerLoop, coreWorker, batchLoop.
// ============================================================


// ============================================================
// PRE-IMPLEMENTED: Constructor / Destructor
// ============================================================

Scheduler::Scheduler(const SystemConfig& config)
    : config(config), cores(config.numCPU, nullptr) {}

Scheduler::~Scheduler() {
    stop(); // Ensure threads are cleaned up when the object is destroyed
}


// ============================================================
// TODO (Role 3): Implement start()
// Launch schedulerThread, numCPU worker threads, and batchThread.
//
// Template:
//   running = true;
//   schedulerThread = std::thread(&Scheduler::schedulerLoop, this);
//   for (int i = 0; i < config.numCPU; i++)
//       workers.emplace_back(&Scheduler::coreWorker, this, i);
//   batchThread = std::thread(&Scheduler::batchLoop, this);
// ============================================================
void Scheduler::start() {

    // TODO: implement body here

}


// ============================================================
// TODO (Role 3): Implement stop()
// Signal all threads to finish, then join them.
//
// Template:
//   if (!running) return;
//   running = false;
//   batchGenerating = false;
//   if (schedulerThread.joinable()) schedulerThread.join();
//   for (auto& w : workers) if (w.joinable()) w.join();
//   workers.clear();
//   if (batchThread.joinable()) batchThread.join();
// ============================================================
void Scheduler::stop() {

    // TODO: implement body here

}


// ============================================================
// TODO (Role 3): Implement addProcess()
//
// Template:
//   std::lock_guard<std::mutex> lock(mtx);
//   readyQueue.push_back(proc);
//   allProcesses.push_back(proc);
// ============================================================
void Scheduler::addProcess(std::shared_ptr<Process> proc) {
    (void)proc;
    // TODO: implement body here

}


// ============================================================
// TODO (Role 3): Implement findProcess()
//
// Template:
//   std::lock_guard<std::mutex> lock(mtx);
//   for (const auto& p : allProcesses)
//       if (p->name == name) return p;
//   return nullptr;
// ============================================================
std::shared_ptr<Process> Scheduler::findProcess(const std::string& name) {
    (void)name;
    // TODO: implement body here

    return nullptr;
}


// ============================================================
// PRE-IMPLEMENTED: Batch controls
// ============================================================

void Scheduler::startBatch() { batchGenerating = true; }
void Scheduler::stopBatch()  { batchGenerating = false; }
bool Scheduler::isBatchRunning() const { return batchGenerating; }


// ============================================================
// TODO (Role 3): Implement getActiveCoreCount()
// Count how many slots in cores[] are non-null.
//
// Template:
//   std::lock_guard<std::mutex> lock(mtx);
//   int active = 0;
//   for (const auto& c : cores) if (c != nullptr) active++;
//   return active;
// ============================================================
int Scheduler::getActiveCoreCount() {

    // TODO: implement body here

    return 0;
}


// ============================================================
// PRE-IMPLEMENTED: Simple metric getters
// ============================================================

int Scheduler::getTotalCoreCount() const {
    return config.numCPU;
}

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


// ============================================================
// TODO (Role 3): Implement getRunningProcesses()
// Collect non-null entries from cores[] into a vector snapshot.
//
// Template:
//   std::lock_guard<std::mutex> lock(mtx);
//   std::vector<std::shared_ptr<Process>> result;
//   for (const auto& c : cores) if (c != nullptr) result.push_back(c);
//   return result;
// ============================================================
std::vector<std::shared_ptr<Process>> Scheduler::getRunningProcesses() {

    // TODO: implement body here

    return {};
}


// ============================================================
// TODO (Role 3): Implement schedulerLoop()
// Central tick loop. See Scheduler.h for detailed step-by-step.
//
// Key points:
//   - Runs on its own thread; loop while (running).
//   - Each cycle: increment cpuCycles, wake sleeping procs,
//     dispatch ready→idle cores, (RR) preempt quantum-expired procs.
//   - All queue/core operations require holding mtx.
//   - Sleep ~10ms between cycles to prevent busy-spinning.
//
// FCFS vs RR difference:
//   FCFS: skip step 4 (no preemption).
//   RR:   add step 4 — if quantumUsed >= quantumCycles and not finished,
//         move process back to readyQueue and free the core.
// ============================================================
void Scheduler::schedulerLoop() {

    // TODO: implement body here

}


// ============================================================
// TODO (Role 3): Implement coreWorker(coreId)
// Per-core execution loop. See Scheduler.h for detailed steps.
//
// Key points:
//   - Runs on its own thread; loop while (running).
//   - Check cores[coreId] under lock; skip if nullptr.
//   - delay-per-exec: use a busy-wait loop (while loop counting
//     cycles) or approximate with a sleep for testing.
//   - After executeNext(), check state:
//       WAITING  → move to waitingQueue, clear cores[coreId].
//       FINISHED → move to finishedList, clear cores[coreId].
//
// @param coreId  Index of the CPU core this thread manages
// ============================================================
void Scheduler::coreWorker(int coreId) {
    (void)coreId;
    // TODO: implement body here

}


// ============================================================
// TODO (Role 3 / Role 4): Implement batchLoop()
// Auto-generates processes named p01, p02, ... when batchGenerating.
// See Scheduler.h for detailed steps.
//
// Naming: use std::setw(2) and std::setfill('0') for zero-padding:
//   std::ostringstream oss;
//   oss << "p" << std::setw(2) << std::setfill('0') << currentId;
//   std::string pname = oss.str(); // e.g. "p01", "p10", "p1240"
//
// Frequency: batchProcessFreq is in CPU cycles. You can approximate
//   by sleeping batchProcessFreq * some_ms between generations.
// ============================================================
void Scheduler::batchLoop() {

    // TODO: implement body here

}
