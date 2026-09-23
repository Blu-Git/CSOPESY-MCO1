#pragma once

class ReportUtil {
public:
    // Constructor
    ReportUtil();
    
    // The main function called by your main.cpp when "report-util" is typed
    void start();

private:
    // Helper function to calculate CPU utilization percentage
    double calculateCPUUtilization(int activeCores, int totalCores) const;
};