#pragma once

#include "Config.h"
#include "ProcessModel.h"
#include <deque>
#include <vector>
#include <thread>
#include <mutex>
#include <atomic>
#include <memory>
#include <string>

// ============================================================
// Scheduler.h  —  Role 3
// ============================================================
// The Scheduler manages the multi-core CPU simulation.
// It owns:
//   - A ready queue (deque) of processes waiting for a core
//   - A waiting queue for sleeping processes (SLEEP instruction)
//   - A cores[] vector tracking which process is on each core
//   - A finished list of completed processes
//   - A batch thread (for scheduler-start / scheduler-stop)
//   - Worker threads — one per CPU core
//
// Threading model:
//   - schedulerLoop() runs on its own thread (schedulerThread).
//     It manages the ready/waiting queues, dispatches processes
//     to cores, and handles RR preemption.
//   - coreWorker(coreId) runs on its own thread (one per core).
//     Each worker repeatedly checks its assigned slot in cores[],
//     executes one instruction if a process is assigned, then
//     checks for WAITING/FINISHED state and updates accordingly.
//   - batchLoop() runs on batchThread.
//     It creates new processes every batchProcessFreq ticks when
//     batchGenerating is true.
//
// Synchronization:
//   All access to readyQueue, waitingQueue, cores[], finishedList,
//   and allProcesses must be protected by std::lock_guard<std::mutex>(mtx).
// ============================================================

class Scheduler {
public:
    // --------------------------------------------------------
    // Constructor / Destructor  [PRE-IMPLEMENTED]
    // @param config  Loaded system configuration from config.txt
    // --------------------------------------------------------
    explicit Scheduler(const SystemConfig& config);
    ~Scheduler(); // Calls stop() automatically

    // --------------------------------------------------------
    // start()
    // Starts the scheduler and all core worker threads.
    //
    // TODO (Role 3): Implement in Scheduler.cpp
    //   1. Set running = true.
    //   2. Launch schedulerThread = std::thread(&Scheduler::schedulerLoop, this).
    //   3. For i in [0, config.numCPU): launch workers[i] = std::thread(&Scheduler::coreWorker, this, i).
    //   4. Launch batchThread = std::thread(&Scheduler::batchLoop, this).
    // --------------------------------------------------------
    void start();

    // --------------------------------------------------------
    // stop()
    // Signals all threads to stop and waits for them to finish.
    //
    // TODO (Role 3): Implement in Scheduler.cpp
    //   1. If !running, return early (already stopped).
    //   2. Set running = false; batchGenerating = false.
    //   3. Join schedulerThread, all worker threads, batchThread (if joinable).
    //   4. Clear the workers vector.
    // --------------------------------------------------------
    void stop();

    // --------------------------------------------------------
    // addProcess(proc)
    // Adds a new process to the ready queue and allProcesses list.
    //
    // TODO (Role 3): Implement in Scheduler.cpp
    //   1. Lock mtx.
    //   2. Push proc to readyQueue (back) and allProcesses.
    //
    // @param proc  Shared pointer to a freshly created Process
    // --------------------------------------------------------
    void addProcess(std::shared_ptr<Process> proc);

    // --------------------------------------------------------
    // findProcess(name)
    // Searches allProcesses for a process with the given name.
    // Used by 'screen -r <name>' in main.cpp.
    //
    // TODO (Role 3): Implement in Scheduler.cpp
    //   1. Lock mtx.
    //   2. Iterate allProcesses, return the first whose name == name.
    //   3. Return nullptr if not found.
    //
    // @param  name  Process name to search for
    // @return shared_ptr<Process> or nullptr if not found
    // --------------------------------------------------------
    std::shared_ptr<Process> findProcess(const std::string& name);

    // ---- Batch generation controls (used by 'scheduler-start' / 'scheduler-stop') ----

    // PRE-IMPLEMENTED: Sets batchGenerating = true
    void startBatch();

    // PRE-IMPLEMENTED: Sets batchGenerating = false
    void stopBatch();

    // PRE-IMPLEMENTED: Returns batchGenerating flag
    bool isBatchRunning() const;

    // ---- Metrics for screen -ls and report-util (Role 4 uses these) ----

    // TODO (Role 3): Returns the number of cores currently running a process.
    //   Lock mtx, count non-null entries in cores[].
    // @return int — number of active cores
    int getActiveCoreCount();

    // PRE-IMPLEMENTED: Returns config.numCPU
    int getTotalCoreCount() const;

    // PRE-IMPLEMENTED: Returns readyQueue.size() (thread-safe)
    int getReadyQueueSize();

    // PRE-IMPLEMENTED: Returns waitingQueue.size() (thread-safe)
    int getWaitingQueueSize();

    // TODO (Role 3): Returns a snapshot of all processes currently on cores[].
    //   Lock mtx, collect non-null entries from cores[] into a vector.
    // @return vector<shared_ptr<Process>> — currently running processes
    std::vector<std::shared_ptr<Process>> getRunningProcesses();

    // PRE-IMPLEMENTED: Returns a copy of finishedList (thread-safe)
    std::vector<std::shared_ptr<Process>> getFinishedProcesses();

private:
    SystemConfig config;

    // Atomic flags (no mutex needed for these simple booleans)
    std::atomic<bool>     running{false};
    std::atomic<bool>     batchGenerating{false};
    std::atomic<uint64_t> cpuCycles{0};  // Global CPU tick counter

    int processCounter{0}; // Used to generate sequential batch process names (p01, p02, ...)

    // Shared data structures — ALL accesses must hold mtx
    std::mutex                              mtx;
    std::deque<std::shared_ptr<Process>>   readyQueue;    // Processes waiting for a core
    std::vector<std::shared_ptr<Process>>  waitingQueue;  // Sleeping processes
    std::vector<std::shared_ptr<Process>>  cores;         // cores[i] = process on core i (nullptr if idle)
    std::vector<std::shared_ptr<Process>>  finishedList;  // Completed processes
    std::vector<std::shared_ptr<Process>>  allProcesses;  // ALL processes ever added (for findProcess)

    // Threads
    std::thread              schedulerThread;
    std::vector<std::thread> workers;
    std::thread              batchThread;

    // --------------------------------------------------------
    // schedulerLoop()  [runs on schedulerThread]
    // The central scheduler tick loop. Runs until running = false.
    //
    // TODO (Role 3): Implement in Scheduler.cpp
    //   Each iteration (one CPU cycle):
    //     Lock mtx.
    //     1. Increment cpuCycles.
    //     2. Update waiting queue:
    //          For each process p in waitingQueue:
    //            p->sleepTicksRemaining--;
    //            If sleepTicksRemaining <= 0:
    //              p->state = READY; move p to readyQueue; erase from waitingQueue.
    //     3. Dispatch ready processes to idle cores:
    //          For each core i where cores[i] == nullptr:
    //            If readyQueue is not empty:
    //              Pop front, assign to cores[i].
    //              Set p->coreId = i, p->state = RUNNING, p->quantumUsed = 0.
    //     4. (RR only) Preempt processes that have exceeded quantum:
    //          If config.scheduler == "rr":
    //            For each core i where cores[i] != nullptr:
    //              If p->quantumUsed >= config.quantumCycles AND !p->isFinished():
    //                p->state = READY; p->coreId = -1;
    //                Push p back to readyQueue; cores[i] = nullptr.
    //     Unlock mtx.
    //     Sleep a small amount (e.g. std::this_thread::sleep_for(10ms))
    //     to avoid busy-spinning the scheduler thread.
    // --------------------------------------------------------
    void schedulerLoop();

    // --------------------------------------------------------
    // coreWorker(coreId)  [runs on workers[coreId] thread]
    // One worker thread per CPU core. Runs until running = false.
    //
    // TODO (Role 3): Implement in Scheduler.cpp
    //   Each iteration:
    //     1. Lock mtx, get p = cores[coreId], unlock.
    //     2. If p == nullptr: sleep 5ms, continue.
    //     3. If delay-per-exec > 0: busy-wait for that many cycles.
    //        (Simplification: sleep for delayPerExec * some_ms to simulate busy-wait)
    //     4. p->executeNext(coreId, cpuCycles).
    //     5. p->quantumUsed++.
    //     6. Lock mtx.
    //        If p->state == WAITING:
    //          Move p to waitingQueue; cores[coreId] = nullptr.
    //        Else if p->isFinished():
    //          p->state = FINISHED;
    //          Move p to finishedList; cores[coreId] = nullptr.
    //        Unlock mtx.
    //
    // @param coreId  Index of this worker's CPU core (0-based)
    // --------------------------------------------------------
    void coreWorker(int coreId);

    // --------------------------------------------------------
    // batchLoop()  [runs on batchThread]
    // Generates new processes at batch-process-freq intervals
    // when batchGenerating = true. Runs until running = false.
    //
    // TODO (Role 4 + Role 3 coordination): Implement in Scheduler.cpp
    //   while (running) {
    //     if (batchGenerating) {
    //       Lock mtx; processCounter++; currentId = processCounter; unlock.
    //       Build name: "p" + zero-padded currentId (e.g. p01, p02, ..., p1240)
    //       Create proc = Process::createRandomProcess(currentId, name, minIns, maxIns).
    //       Call addProcess(proc).
    //       Wait for batchProcessFreq ticks (you can approximate with a sleep).
    //     } else {
    //       sleep 50ms (idle wait).
    //     }
    //   }
    //
    // Naming convention from rubric: "p01", "p02", ..., "p1240"
    //   Use: std::ostringstream oss; oss << "p" << std::setw(2) << std::setfill('0') << currentId;
    // --------------------------------------------------------
    void batchLoop();
};
