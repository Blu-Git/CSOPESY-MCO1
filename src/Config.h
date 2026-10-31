#pragma once

#include <string>
#include <cstdint>

// ============================================================
// Config.h  —  Role 1
// ============================================================
// Defines the SystemConfig struct that stores all parameters
// read from config.txt. This is shared across all modules.
//
// config.txt format (space-separated key-value pairs):
//   num-cpu          <int>      [1, 128]
//   scheduler        "fcfs"|"rr"
//   quantum-cycles   <uint32>   [1, 2^32-1]  (only used when scheduler = rr)
//   batch-process-freq <uint32> [1, 2^32-1]
//   min-ins          <uint32>   [1, 2^32-1]
//   max-ins          <uint32>   [min-ins, 2^32-1]
//   delay-per-exec   <uint32>   [0, 2^32-1]
//
// String values may be optionally wrapped in double quotes.
// Lines beginning with '#' are treated as comments.
// ============================================================

struct SystemConfig {
    int      numCPU           = 4;       // Number of simulated CPU cores [1, 128]
    std::string scheduler     = "rr";   // Scheduling algorithm: "fcfs" or "rr"
    uint32_t quantumCycles    = 5;       // Time quantum for Round Robin (in CPU cycles)
    uint32_t batchProcessFreq = 1;       // Frequency (in cycles) at which new batch processes are generated
    uint32_t minIns           = 1000;    // Minimum number of instructions per auto-generated process
    uint32_t maxIns           = 2000;    // Maximum number of instructions per auto-generated process
    uint32_t delayPerExec     = 0;       // Busy-wait delay (in cycles) applied before each instruction execution
};
