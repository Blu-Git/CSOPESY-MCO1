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
//     It advances global cycles, manages sleeping processes,
//     and dispatches ready processes to available cores.
//   - coreWorker(coreId) runs on its own thread (one per core).
//     Each worker repeatedly checks its assigned slot in cores[],
//     paces execution to 1 tick (+ delay-per-exec), executes the
//     next instruction, and handles preemption/completion/sleep.
//   - batchLoop() runs on batchThread.
//     It creates new processes every batchProcessFreq ticks when
//     batchGenerating is true, skipping any names taken via screen -s.
//
// Synchronization:
//   All access to readyQueue, waitingQueue, cores[], finishedList,
//   and allProcesses is protected by std::lock_guard<std::mutex>(mtx).
// ============================================================

class Scheduler {
public:
    // Simulation tick duration in milliseconds (10 ms per CPU tick)
    static constexpr int TICK_MS = 10;

    // Constructor / Destructor
    explicit Scheduler(const SystemConfig& config);
    ~Scheduler();

    // Starts the scheduler, core worker threads, and batch generator
    void start();

    // Signals all threads to stop and joins them cleanly
    void stop();

    // Adds a newly created process to the ready queue and allProcesses registry
    void addProcess(std::shared_ptr<Process> proc);

    // Searches allProcesses for a process with the given name (active or finished)
    std::shared_ptr<Process> findProcess(const std::string& name);

    // Allocates next sequential unique PID
    int nextPid();

    // Batch process generation controls (scheduler-start / scheduler-stop)
    void startBatch();
    void stopBatch();
    bool isBatchRunning() const;

    // Metrics for screen -ls and report-util
    int getActiveCoreCount();
    int getTotalCoreCount() const;
    int getReadyQueueSize();
    int getWaitingQueueSize();
    std::vector<std::shared_ptr<Process>> getRunningProcesses();
    std::vector<std::shared_ptr<Process>> getFinishedProcesses();

private:
    SystemConfig config;

    // Atomic flags
    std::atomic<bool>     running{false};
    std::atomic<bool>     batchGenerating{false};
    std::atomic<uint64_t> cpuCycles{0};  // Global CPU tick counter

    int processCounter{0}; // Tracks process IDs and naming sequences

    // Shared data structures — access protected by mtx
    std::mutex                             mtx;
    std::deque<std::shared_ptr<Process>>   readyQueue;    // Processes waiting for an idle core
    std::vector<std::shared_ptr<Process>>  waitingQueue;  // Sleeping processes
    std::vector<std::shared_ptr<Process>>  cores;         // cores[i] = process currently on core i
    std::vector<std::shared_ptr<Process>>  finishedList;  // Completed processes
    std::vector<std::shared_ptr<Process>>  allProcesses;  // All processes ever registered

    // Threads
    std::thread              schedulerThread;
    std::vector<std::thread> workers;
    std::thread              batchThread;

    // Central scheduler dispatch loop
    void schedulerLoop();

    // Core worker execution loop (one thread per CPU core)
    void coreWorker(int coreId);

    // Batch generation loop (runs on batchThread)
    void batchLoop();
};
