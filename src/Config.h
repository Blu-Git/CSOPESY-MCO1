#pragma once

#include <cstdint>
#include <string>

struct SystemConfig {
  int numCPU = 4;               // Number of simulated CPU cores [1, 128]
  std::string scheduler = "rr"; // Scheduling algorithm: "fcfs" or "rr"
  uint32_t quantumCycles = 5;   // Time quantum for Round Robin (in CPU cycles)
  uint32_t batchProcessFreq =
      1; // Frequency (in cycles) at which new batch processes are generated
  uint32_t minIns =
      1000; // Minimum number of instructions per auto-generated process
  uint32_t maxIns =
      2000; // Maximum number of instructions per auto-generated process
  uint32_t delayPerExec = 0; // Busy-wait delay (in cycles) applied before each
                             // instruction execution
};
