#pragma once

#include <cstdint>
#include <string>

/**
 * @file Config.h
 * @brief System configuration data structure.
 * @author Role 1
 *
 * Holds all system parameters loaded from config.txt during the "initialize" command.
 * Parameters from MCO1 handle CPU scheduling; parameters added for MO2 handle
 * virtual memory, frame partitioning, and process memory limits.
 */
struct SystemConfig {
  // ==========================================
  // MCO1 Parameters: CPU Scheduling
  // ==========================================

  /// Number of simulated CPU worker cores. Valid range: [1, 128].
  int numCPU = 4;

  /// Scheduling algorithm policy: "fcfs" (First-Come, First-Served) or "rr" (Round Robin).
  std::string scheduler = "rr";

  /// Time slice given per processor core under Round Robin scheduling (in CPU cycles). Range: [1, inf).
  uint32_t quantumCycles = 5;

  /// Frequency (in CPU cycles) at which new batch processes are auto-generated. Range: [1, inf).
  uint32_t batchProcessFreq = 1;

  /// Minimum instruction count per auto-generated process. Range: [1, inf).
  uint32_t minIns = 1000;

  /// Maximum instruction count per auto-generated process. Range: [minIns, inf).
  uint32_t maxIns = 2000;

  /// Busy-wait delay cycles applied before each instruction execution. Range: [0, inf).
  uint32_t delayPerExec = 0;

  // ==========================================
  // MO2 Parameters: Memory Management
  // ==========================================

  /// Maximum overall physical memory available to the system in bytes. Must be a power of 2.
  /// Example: 16384 (16 KiB), 65536 (64 KiB).
  uint32_t maxOverallMem = 16384;

  /// Memory size in bytes per physical frame and virtual page. Must be a power of 2.
  /// Total number of physical frames = maxOverallMem / memPerFrame.
  /// Example: 256 bytes.
  uint32_t memPerFrame = 256;

  /// Minimum memory required for each process created via batch generation ("scheduler-start").
  /// Must be a power of 2 and >= 64 bytes (to hold the 64-byte symbol table on Page 0).
  uint32_t minMemPerProc = 64;

  /// Maximum memory allocated for each process created via batch generation ("scheduler-start").
  /// Must be a power of 2 and >= minMemPerProc.
  uint32_t maxMemPerProc = 1024;
};
