#include "ReportUtil.h"
#include <iostream>
#include <fstream>
#include <iomanip>
#include <sstream>

// ============================================================
// ReportUtil.cpp  —  Role 4
// ============================================================
// Implements the three reporting functions.
// generateReport() is the core logic; the other two call it.
// ============================================================


// ============================================================
// TODO (Role 4): Implement generateReport()
// Builds the full formatted system status report string.
// See ReportUtil.h for the detailed format specification.
//
// Template:
//   int totalCores     = scheduler.getTotalCoreCount();
//   int activeCores    = scheduler.getActiveCoreCount();
//   int availableCores = totalCores - activeCores;
//   double utilization = (totalCores > 0)
//       ? (static_cast<double>(activeCores) / totalCores) * 100.0
//       : 0.0;
//
//   auto running  = scheduler.getRunningProcesses();
//   auto finished = scheduler.getFinishedProcesses();
//
//   std::ostringstream oss;
//   oss << "CPU utilization: " << static_cast<int>(utilization) << "%\n";
//   oss << "Cores used: " << activeCores << "\n";
//   oss << "Cores available: " << availableCores << "\n";
//   oss << "------------------------------------------------\n";
//   oss << "Running processes:\n";
//   for (const auto& p : running) {
//       oss << std::left << std::setw(12) << p->name
//           << "(" << p->createdAt << ")"
//           << "   Core: " << p->coreId
//           << "   " << p->counter << " / " << p->commands.size() << "\n";
//   }
//   oss << "\nFinished processes:\n";
//   for (const auto& p : finished) {
//       oss << std::left << std::setw(12) << p->name
//           << "(" << p->createdAt << ")"
//           << "   Finished   "
//           << p->commands.size() << " / " << p->commands.size() << "\n";
//   }
//   oss << "------------------------------------------------\n";
//   return oss.str();
// ============================================================
std::string ReportUtil::generateReport(Scheduler& scheduler) {
    (void)scheduler;
    // TODO: implement body here

    return ""; // REMOVE THIS LINE after implementing
}


// ============================================================
// TODO (Role 4): Implement printScreenLs()
// Simply output the report string to stdout.
//
// Template:
//   std::cout << generateReport(scheduler);
// ============================================================
void ReportUtil::printScreenLs(Scheduler& scheduler) {
    (void)scheduler;
    // TODO: implement body here

}


// ============================================================
// TODO (Role 4): Implement writeReportFile()
// Write the report to a file and print confirmation.
//
// Template:
//   std::ofstream outFile(filename);
//   if (!outFile.is_open()) {
//       std::cout << "Error: Could not open " << filename << " for writing.\n";
//       return false;
//   }
//   outFile << generateReport(scheduler);
//   outFile.close();
//   std::cout << "Report generated at " << filename << "!\n";
//   return true;
// ============================================================
bool ReportUtil::writeReportFile(Scheduler& scheduler, const std::string& filename) {
    (void)scheduler; (void)filename;
    // TODO: implement body here

    return false; // REMOVE THIS LINE after implementing
}
