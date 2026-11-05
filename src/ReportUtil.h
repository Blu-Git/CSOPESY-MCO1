#pragma once

#include "Scheduler.h"
#include <string>

// screen -ls prints the report; report-util saves the same text to a file.
class ReportUtil {
public:
  static std::string generateReport(Scheduler &scheduler);
  static void printScreenLs(Scheduler &scheduler);
  static bool writeReportFile(Scheduler &scheduler,
                              const std::string &filename = "csopesy-log.txt");
};
