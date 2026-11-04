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


std::string ReportUtil::generateReport(Scheduler& scheduler) {
    int totalCores = scheduler.getTotalCoreCount();
    int activeCores = scheduler.getActiveCoreCount();
    int availableCores = totalCores - activeCores;
    double utilization = (totalCores > 0) ? (static_cast<double>(activeCores) / totalCores) * 100.0 : 0.0;
    
    auto running = scheduler.getRunningProcesses();
    auto finished = scheduler.getFinishedProcesses();

    std::ostringstream oss;
    oss << "CPU utilization: " << static_cast<int>(utilization) << "%\n";
    oss << "Cores used: " << activeCores << "\n";
    oss << "Cores available: " << availableCores << "\n";
    oss << "------------------------------------------------\n";
    oss << "Running processes:\n";

    for (const auto& p : running) {
        oss << std::left << std::setw(12) << p->name
            << "(" << p->createdAt << ")"
            << "   Core: " << p->coreId
            << "   " << p->counter << " / " << p->commands.size() << "\n";
    }

    oss << "\nFinished processes:\n";

    for (const auto& p : finished) {
        oss << std::left << std::setw(12) << p->name
            << "(" << p->createdAt << ")"
            << "   Finished   "
            << p->counter << " / " << p->commands.size() << "\n";
    }

    oss << "------------------------------------------------\n";
    return oss.str();
}


void ReportUtil::printScreenLs(Scheduler& scheduler) {
    std::cout << generateReport(scheduler);
}


bool ReportUtil::writeReportFile(Scheduler& scheduler, const std::string& filename) {
    std::ofstream outFile(filename);
    if (!outFile.is_open()) {
        std::cout << "Error: Could not open " << filename << " for writing.\n";
        return false;
    }

    outFile << generateReport(scheduler);
    outFile.close();
    std::cout << "Report generated at /" << filename << "!\n";
    return true;
}
