#pragma once

#include "Config.h"
#include "ProcessModel.h"
#include <atomic>
#include <deque>
#include <memory>
#include <mutex>
#include <string>
#include <thread>
#include <vector>

// Threads: one scheduler thread (ticks + dispatch), one worker per core,
// one batch thread. All queues and cores[] are guarded by mtx.
class Scheduler {
public:
  static constexpr int TICK_MS = 10; // real time per CPU tick
  static constexpr int EXEC_MS = 2;  // real time per instruction on a core

  explicit Scheduler(const SystemConfig &config);
  ~Scheduler();

  void start();
  void stop();

  void addProcess(std::shared_ptr<Process> proc);
  std::shared_ptr<Process>
  findProcess(const std::string &name); // includes finished
  int nextPid();

  void startBatch();
  void stopBatch();
  bool isBatchRunning() const;

  int getActiveCoreCount();
  int getTotalCoreCount() const;
  int getReadyQueueSize();
  int getWaitingQueueSize();
  std::vector<std::shared_ptr<Process>> getRunningProcesses();
  std::vector<std::shared_ptr<Process>> getFinishedProcesses();

private:
  SystemConfig config;

  std::atomic<bool> running{false};
  std::atomic<bool> batchGenerating{false};
  std::atomic<uint64_t> cpuCycles{0};

  int processCounter{0};   // process IDs
  int batchNameCounter{0}; // batch names p01, p02, ...

  std::mutex mtx;
  std::deque<std::shared_ptr<Process>> readyQueue;
  std::vector<std::shared_ptr<Process>> waitingQueue; // sleeping processes
  std::vector<std::shared_ptr<Process>> cores;        // nullptr = idle core
  std::vector<std::shared_ptr<Process>> finishedList;
  std::vector<std::shared_ptr<Process>> allProcesses;

  std::thread schedulerThread;
  std::vector<std::thread> workers;
  std::thread batchThread;

  void schedulerLoop();
  void coreWorker(int coreId);
  void batchLoop();
};
