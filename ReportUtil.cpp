#include "ReportUtil.h"
#include <iostream>
#include <iomanip> // For std::setprecision

ReportUtil::ReportUtil() {
    // Initialization for reporting variables, if any are needed in the future
}

void ReportUtil::start() {
    std::cout << "report-util command recognized. Doing something.\n";
    std::cout << "------------------------------------------\n";
    
    // To be updated when Scheduler class is completed.
    int totalCores = 4;        
    int activeCores = 2;       
    int processesInReady = 5;  
    int processesInWaiting = 1;

    // Ensure we don't divide by zero if the config hasn't been loaded yet
    if (totalCores <= 0) {
        std::cout << "Error: System not initialized or no CPUs available.\n";
        return;
    }

    double utilization = calculateCPUUtilization(activeCores, totalCores);

    // Print the system metrics
    std::cout << "SYSTEM UTILIZATION REPORT\n";
    std::cout << "------------------------------------------\n";
    std::cout << "CPU Cores:        " << activeCores << " active / " << totalCores << " total\n";
    
    // Formatting the percentage to 2 decimal places
    std::cout << "CPU Utilization:  " << std::fixed << std::setprecision(2) << utilization << "%\n";
    
    std::cout << "Ready Queue:      " << processesInReady << " processes\n";
    std::cout << "Waiting Queue:    " << processesInWaiting << " processes\n";
    std::cout << "------------------------------------------\n";
}

double ReportUtil::calculateCPUUtilization(int activeCores, int totalCores) const {
    if (totalCores == 0) return 0.0;
    
    // Cast to double to ensure floating-point division
    return (static_cast<double>(activeCores) / static_cast<double>(totalCores)) * 100.0;
}