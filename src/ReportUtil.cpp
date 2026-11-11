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
  std::cout << "--------------------------------------------\n";
  std::cout << "| PROCESS-SMI V01.00  Driver Version: 01.00|\n";
  std::cout << "--------------------------------------------\n";
  std::cout << "// TODO [Role 4]: Implement process-smi display\n";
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
  std::cout << "// TODO [Role 4]: Implement vmstat display\n";
}
