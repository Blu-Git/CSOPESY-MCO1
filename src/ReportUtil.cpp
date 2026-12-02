#include "ReportUtil.h"
#include <fstream>
#include <iomanip>
#include <iostream>
#include <sstream>

std::string ReportUtil::formatMiB(uint64_t bytes) {
  // Pre-implemented helper for Role 4: converts byte count to MiB string
  return std::to_string(bytes / 1048576) + "MiB";
}

std::string ReportUtil::generateReport(Scheduler &scheduler) {
  // MCO1 Report Generation (Fully Implemented)
  std::ostringstream ss;
  int active = scheduler.getActiveCoreCount();
  int total = scheduler.getTotalCoreCount();
  int util = (total > 0) ? (active * 100 / total) : 0;

  ss << "CPU utilization: " << util << "%\n";
  ss << "Cores used: " << active << "\n";
  ss << "Cores available: " << (total - active) << "\n\n";

  ss << "--------------------------------------------\n";
  ss << "Running processes:\n";
  auto running = scheduler.getRunningProcesses();
  for (const auto &p : running) {
    int cur = p->counter.load();
    int tot = static_cast<int>(p->commands.size());
    ss << std::left << std::setw(12) << p->name
       << "  (" << p->createdAt << ")  "
       << "Core:" << p->coreId << "  "
       << cur << " / " << tot << "\n";
  }

  ss << "\nFinished processes:\n";
  auto finished = scheduler.getFinishedProcesses();
  for (const auto &p : finished) {
    int tot = static_cast<int>(p->commands.size());
    ss << std::left << std::setw(12) << p->name
       << "  (" << p->createdAt << ")  "
       << (p->hasMemoryViolation ? "CRASHED" : "Finished") << "  "
       << tot << " / " << tot << "\n";
  }
  ss << "--------------------------------------------\n";
  return ss.str();
}

void ReportUtil::printScreenLs(Scheduler &scheduler) {
  // MCO1 screen -ls Console Output (Fully Implemented)
  std::cout << generateReport(scheduler);
}

bool ReportUtil::writeReportFile(Scheduler &scheduler, const std::string &filename) {
  // MCO1 report-util File Output (Fully Implemented)
  std::ofstream out(filename);
  if (!out.is_open()) {
    std::cout << "Error: could not open " << filename << " for writing\n";
    return false;
  }
  out << generateReport(scheduler);
  std::cout << "Report written to " << filename << "\n";
  return true;
}

void ReportUtil::printProcessSmi(Scheduler &scheduler, MemoryManager &memManager) {
  // =========================================================================
  // TODO [Role 4]: Format and Display Main-Menu "process-smi" (MO2)
  // =========================================================================
  // INSTRUCTIONS:
  // 1. Calculate CPU Utilization: (activeCores / totalCores) * 100.
  // 2. Query running processes from scheduler.getRunningProcesses().
  // 3. Compute used memory in bytes by summing proc->memorySize for each running process.
  // 4. Compute physical memory limit: totalFrames * frameSize (from memManager).
  // 5. Format output EXACTLY matching the rubric mockup:
  //    --------------------------------------------
  //    | PROCESS-SMI V01.00  Driver Version: 01.00|
  //    --------------------------------------------
  //    CPU-Util: X%
  //    Memory Usage: XMiB / YMiB
  //    Memory Util: Z%
  //    ============================================
  //    Running processes and memory usage:
  //    --------------------------------------------
  //    process05  134MiB
  //    process06  134MiB
  //    --------------------------------------------
  // =========================================================================
  (void)scheduler;
  (void)memManager;

  int activeCores = scheduler.getActiveCoreCount();
  int totalCores = scheduler.getTotalCoreCount();
  int cpuUtil = (totalCores > 0) ? (activeCores * 100 / totalCores) : 0;

  auto running = scheduler.getRunningProcesses();
  uint64_t usedBytes = 0;
  for (const auto &process : running) {
    usedBytes += process->memorySize;
  }

  auto activeSizes = memManager.getActiveProcessSizes();
  uint64_t totalBytes = 0;
  for (const auto &s : activeSizes) {
    totalBytes += s.second;
  }

  uint64_t usedMiB = usedBytes / 1048576;
  uint64_t maxMiB = totalBytes / 1048576;
  int memUtil = (totalBytes > 0) ? static_cast<int>((usedBytes * 100) / totalBytes) : 0;
  
  std::cout << "--------------------------------------------\n";
  std::cout << "| PROCESS-SMI V01.00  Driver Version: 01.00|\n";
  std::cout << "--------------------------------------------\n";
  std::cout << "CPU-Util: " << cpuUtil << "%\n";
  std::cout << "Memory Usage: " << usedMiB << "MiB / " << maxMiB << "MiB\n";
  std::cout << "Memory Util: " << memUtil << "%\n";
  std::cout << "============================================\n";
  std::cout << "Running processes and memory usage:\n";
  std::cout << "--------------------------------------------\n";
  for (const auto &process : running) {
    std::cout << process->name << "  " << formatMiB(process->memorySize) << "\n";
  }
  std::cout << "--------------------------------------------\n";
}

void ReportUtil::printVmstat(Scheduler &scheduler, MemoryManager &memManager) {
  // =========================================================================
  // TODO [Role 4]: Format and Display Main-Menu "vmstat" (MO2)
  // =========================================================================
  // INSTRUCTIONS:
  // 1. Calculate memory breakdown in BYTES (per specification):
  //    - Total memory: total physical memory in bytes.
  //    - Used memory: sum of memorySize for all currently running active processes.
  //    - Free memory: Total memory - Used memory.
  // 2. Query CPU ticks:
  //    - Idle ticks: scheduler.getIdleCpuTicks()
  //    - Active ticks: scheduler.getActiveCpuTicks()
  //    - Total ticks: scheduler.getTotalCpuTicks()
  // 3. Query paging statistics:
  //    - Num paged in: memManager.getPagedIn()
  //    - Num paged out: memManager.getPagedOut()
  // 4. Format output strictly matching rubric mockup:
  //    Total Memory: X bytes
  //    Used Memory: X bytes
  //    Free Memory: X bytes
  //
  //    Idle CPU Ticks: X
  //    Active CPU Ticks: X
  //    Total CPU Ticks: X
  //
  //    Num Paged In: X
  //    Num Paged Out: X
  // =========================================================================
  (void)scheduler;
  (void)memManager;

  uint64_t totalMemory = 0;
  for (const auto &s : memManager.getActiveProcessSizes()) {
    totalMemory += s.second;
  }

  uint64_t usedMemory = 0;
  for (const auto &process : scheduler.getRunningProcesses()) {
    usedMemory += process->memorySize;
  }

  uint64_t freeMemory = (totalMemory >= usedMemory) ? (totalMemory - usedMemory) : 0;

  uint64_t idleTicks = scheduler.getIdleCpuTicks();
  uint64_t activeTicks = scheduler.getActiveCpuTicks();
  uint64_t totalTicks = scheduler.getTotalCpuTicks();

  uint64_t numPagedIn = memManager.getPagedIn();
  uint64_t numPagedOut = memManager.getPagedOut();
  
  std::cout << "Total Memory: " << totalMemory << " bytes\n";
  std::cout << "Used Memory: " << usedMemory << " bytes\n";
  std::cout << "Free Memory: " << freeMemory << " bytes\n\n";
  std::cout << "Idle CPU Ticks: " << idleTicks << "\n";
  std::cout << "Active CPU Ticks: " << activeTicks << "\n";
  std::cout << "Total CPU Ticks: " << totalTicks << "\n\n";
  std::cout << "Num Paged In: " << numPagedIn << "\n";
  std::cout << "Num Paged Out: " << numPagedOut << "\n";
}
