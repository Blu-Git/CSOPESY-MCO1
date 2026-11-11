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

class MemoryManager; // Forward declaration of Role 4 MemoryManager

/**
 * @file Scheduler.h
 * @brief Multi-core CPU scheduling engine, tick accounting, and demand paging interaction.
 * @author Role 3 (Keion)
 */

class Scheduler {
public:
  static constexpr int TICK_MS = 10; // Real-time duration per simulated CPU cycle
  static constexpr int EXEC_MS = 2;  // Busy-wait delay interval per instruction

  /**
   * @brief Constructs the scheduler engine.
   * @param config System configuration settings.
   * @param memManager Pointer to the active MemoryManager (can be nullptr for standalone tests).
   */
  explicit Scheduler(const SystemConfig &config, MemoryManager *memManager = nullptr);
  ~Scheduler();

  void start();
  void stop();

  void addProcess(std::shared_ptr<Process> proc);
  std::shared_ptr<Process> findProcess(const std::string &name);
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

  // ==========================================
  // MO2: CPU Tick Accounting Getters (Role 3)
  // ==========================================

  /**
   * @brief Gets total ticks across all cores where a core had no assigned process.
   */
  uint64_t getIdleCpuTicks() const { return idleCpuTicks.load(); }

  /**
   * @brief Gets total ticks across all cores where an instruction was executed.
   */
  uint64_t getActiveCpuTicks() const { return activeCpuTicks.load(); }

  /**
   * @brief Gets total ticks that have elapsed across all CPU cores (idle + active).
   */
  uint64_t getTotalCpuTicks() const { return idleCpuTicks.load() + activeCpuTicks.load(); }

  /**
   * @brief Helper function: returns a uniformly random power-of-2 between lo and hi.
   * Both lo and hi must already be powers of 2.
   * @param lo Lower bound power of 2 (e.g. 64).
   * @param hi Upper bound power of 2 (e.g. 1024).
   * @return uint32_t Selected power-of-2 value.
   */
  static uint32_t randomPow2Between(uint32_t lo, uint32_t hi);

private:
  SystemConfig config;
  MemoryManager *memManager;

  std::atomic<bool> running{false};
  std::atomic<bool> batchGenerating{false};
  std::atomic<uint64_t> cpuCycles{0};

  // MO2 Tick Counters
  std::atomic<uint64_t> idleCpuTicks{0};
  std::atomic<uint64_t> activeCpuTicks{0};

  int processCounter{0};
  int batchNameCounter{0};

  std::mutex mtx;
  std::deque<std::shared_ptr<Process>> readyQueue;
  std::vector<std::shared_ptr<Process>> waitingQueue; // Sleeping processes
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
