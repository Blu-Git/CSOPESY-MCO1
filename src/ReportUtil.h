#pragma once

#include "MemoryManager.h"
#include "Scheduler.h"
#include <string>

/**
 * @file ReportUtil.h
 * @brief System reporting, screen -ls console output, report file generation,
 * and MO2 monitoring utilities: process-smi and vmstat.
 * @author Role 4
 */
class ReportUtil {
public:
  /**
   * @brief Generates formatted report of CPU utilization, cores, and process lists (MCO1).
   * @param scheduler Reference to the running scheduler.
   * @return std::string Formatted report text.
   */
  static std::string generateReport(Scheduler &scheduler);

  /**
   * @brief Displays the active screen list and CPU utilization to console ("screen -ls") (MCO1).
   * @param scheduler Reference to the running scheduler.
   */
  static void printScreenLs(Scheduler &scheduler);

  /**
   * @brief Writes system execution report to disk ("report-util" command) (MCO1).
   * @param scheduler Reference to the running scheduler.
   * @param filename Target log filename (defaults to "csopesy-log.txt").
   * @return true If file was successfully written.
   */
  static bool writeReportFile(Scheduler &scheduler,
                              const std::string &filename = "csopesy-log.txt");

  // ==========================================
  // MO2 Monitoring Commands (Role 4 Templates)
  // ==========================================

  /**
   * @brief Formats and prints the main-menu "process-smi" output matching rubric mockup.
   * Displays CPU utilization %, memory usage (usedMiB / maxMiB), memory utilization %,
   * and a table of running processes with their memory usage in MiB.
   *
   * @param scheduler Reference to the scheduler.
   * @param memManager Reference to the memory manager.
   */
  static void printProcessSmi(Scheduler &scheduler, MemoryManager &memManager);

  /**
   * @brief Formats and prints the main-menu "vmstat" output matching rubric mockup.
   * Displays total/used/free memory in bytes, idle/active/total CPU ticks,
   * and accumulated num paged in / num paged out.
   *
   * @param scheduler Reference to the scheduler.
   * @param memManager Reference to the memory manager.
   */
  static void printVmstat(Scheduler &scheduler, MemoryManager &memManager);

  /**
   * @brief Helper function to format byte counts into MiB string (e.g. "134MiB").
   * @param bytes Number of bytes.
   * @return std::string Formatted string.
   */
  static std::string formatMiB(uint64_t bytes);
};
