#pragma once

#include "Scheduler.h"
#include <string>

// ============================================================
// ReportUtil.h  —  Role 4
// ============================================================
// Provides two public commands from the main loop:
//   'screen -ls'  → printScreenLs()
//   'report-util' → writeReportFile()
//
// Both use generateReport() internally to produce the same
// formatted string. The only difference is that writeReportFile
// also saves it to csopesy-log.txt.
//
// Expected output format (from rubric mockup):
//
//   CPU utilization: 75%
//   Cores used: 3
//   Cores available: 1
//   ------------------------------------------------
//   Running processes:
//   p01        (10/31/2026 11:00:01AM)   Core: 0   45 / 1000
//   p03        (10/31/2026 11:00:02AM)   Core: 1   12 / 500
//
//   Finished processes:
//   p02        (10/31/2026 11:00:01AM)   Finished   1000 / 1000
//   ------------------------------------------------
// ============================================================

class ReportUtil {
public:
    // --------------------------------------------------------
    // generateReport(scheduler)
    // Builds and returns the full formatted status report string.
    //
    // TODO (Role 4): Implement in ReportUtil.cpp
    //   1. Get totalCores = scheduler.getTotalCoreCount().
    //   2. Get activeCores = scheduler.getActiveCoreCount().
    //   3. Compute availableCores = totalCores - activeCores.
    //   4. Compute utilization % = (activeCores / totalCores) * 100.0.
    //      Handle totalCores == 0 edge case (return 0%).
    //   5. Get running = scheduler.getRunningProcesses().
    //   6. Get finished = scheduler.getFinishedProcesses().
    //   7. Use std::ostringstream to build the report:
    //        oss << "CPU utilization: " << (int)utilization << "%\n";
    //        oss << "Cores used: " << activeCores << "\n";
    //        oss << "Cores available: " << availableCores << "\n";
    //        oss << "------------------------------------------------\n";
    //        oss << "Running processes:\n";
    //        For each p in running:
    //          oss << name (left-aligned 12 chars) << "(" << createdAt << ")"
    //              << "   Core: " << coreId << "   " << counter << " / " << commands.size() << "\n";
    //        oss << "\nFinished processes:\n";
    //        For each p in finished:
    //          oss << name << "(" << createdAt << ")"
    //              << "   Finished   " << commands.size() << " / " << commands.size() << "\n";
    //        oss << "------------------------------------------------\n";
    //   8. Return oss.str().
    //
    // Hint: Use std::setw(12) and std::left from <iomanip> to align names.
    //
    // @param  scheduler  Reference to the running Scheduler instance
    // @return std::string  The full formatted report
    // --------------------------------------------------------
    static std::string generateReport(Scheduler& scheduler);

    // --------------------------------------------------------
    // printScreenLs(scheduler)
    // Prints the report to stdout. Called by 'screen -ls'.
    //
    // TODO (Role 4): Implement in ReportUtil.cpp
    //   Simply call: std::cout << generateReport(scheduler);
    //
    // @param scheduler  Reference to the running Scheduler instance
    // --------------------------------------------------------
    static void printScreenLs(Scheduler& scheduler);

    // --------------------------------------------------------
    // writeReportFile(scheduler, filename)
    // Writes the report to csopesy-log.txt (or given filename).
    // Called by 'report-util'. Also prints a confirmation.
    //
    // TODO (Role 4): Implement in ReportUtil.cpp
    //   1. Open std::ofstream outFile(filename).
    //   2. If !outFile.is_open(), print error and return false.
    //   3. outFile << generateReport(scheduler).
    //   4. Close the file.
    //   5. Print: "Report generated at csopesy-log.txt!"
    //   6. Return true.
    //
    // @param  scheduler  Reference to the running Scheduler instance
    // @param  filename   Output file path (default: "csopesy-log.txt")
    // @return bool       true if file written successfully, false on error
    // --------------------------------------------------------
    static bool writeReportFile(Scheduler& scheduler,
                                const std::string& filename = "csopesy-log.txt");
};
