#include "Initializer.h"
#include <fstream>
#include <iostream>
#include <sstream>

Initializer::Initializer() : isInitialized(false) {}

bool Initializer::isPowerOfTwo(uint32_t n) {
  // Pre-implemented helper for Role 1:
  // Bitwise check: a power of 2 has only a single bit set.
  return n > 0 && (n & (n - 1)) == 0;
}

std::string Initializer::cleanToken(const std::string &str) {
  std::string s = str;
  if (s.size() >= 2 && s.front() == '"' && s.back() == '"') {
    s = s.substr(1, s.size() - 2);
  }
  return s;
}

const SystemConfig &Initializer::getConfig() const { return config; }

bool Initializer::getIsInitialized() const { return isInitialized; }

bool Initializer::loadConfig(const std::string &filepath) {
  std::ifstream file(filepath);
  if (!file.is_open()) {
    std::cout << "Error: could not open " << filepath << "\n";
    return false;
  }

  std::string line;
  while (std::getline(file, line)) {
    // Strip inline comments starting with '#'
    size_t commentPos = line.find('#');
    if (commentPos != std::string::npos)
      line = line.substr(0, commentPos);

    std::istringstream iss(line);
    std::string key, valStr;
    if (!(iss >> key))
      continue;
    if (!(iss >> valStr))
      continue;
    valStr = cleanToken(valStr);

    if (key == "scheduler") {
      config.scheduler = valStr;
      continue;
    }

    // Safely parse numeric parameters
    long long value = 0;
    try {
      value = std::stoll(valStr);
    } catch (...) {
      std::cout << "Error: bad value for " << key << ": " << valStr << "\n";
      return false;
    }

    if (value < 0)
      value = 0;

    // =========================================================================
    // MCO1 Parameters (Already Implemented)
    // =========================================================================
    if (key == "num-cpu")
      config.numCPU = (int)value;
    else if (key == "quantum-cycles")
      config.quantumCycles = (uint32_t)value;
    else if (key == "batch-process-freq")
      config.batchProcessFreq = (uint32_t)value;
    else if (key == "min-ins")
      config.minIns = (uint32_t)value;
    else if (key == "max-ins")
      config.maxIns = (uint32_t)value;
    else if (key == "delay-per-exec" || key == "delays-per-exec")
      config.delayPerExec = (uint32_t)value;

    // =========================================================================
    // TODO [Role 1]: Parse New MO2 Memory Management Parameters
    // =========================================================================
    // PARAMETERS TO PARSE:
    //  - "max-overall-mem"  : Maximum physical RAM in bytes (must be power of 2).
    //                         Store in config.maxOverallMem.
    //  - "mem-per-frame"    : Frame and page size in bytes (must be power of 2).
    //                         Store in config.memPerFrame.
    //  - "min-mem-per-proc" : Minimum memory per process for scheduler-start (power of 2, >= 64).
    //                         Store in config.minMemPerProc.
    //  - "max-mem-per-proc" : Maximum memory per process for scheduler-start (power of 2, >= minMemPerProc).
    //                         Store in config.maxMemPerProc.
    //
    // VALIDATION INSTRUCTIONS:
    //  1. Check if the parsed value is a power of 2 using Initializer::isPowerOfTwo(value).
    //     If false, output: "Error: <param> must be a power of 2\n" and return false.
    //  2. Check min-mem-per-proc >= 64 (to fit the 64-byte symbol table on Page 0).
    //  3. Check max-mem-per-proc >= min-mem-per-proc.
    //  4. Check mem-per-frame <= max-overall-mem.
    // =========================================================================
    else if (key == "max-overall-mem") {
      // TODO [Role 1]: Add power-of-2 validation
      config.maxOverallMem = (uint32_t)value;
    } else if (key == "mem-per-frame") {
      // TODO [Role 1]: Add power-of-2 validation
      config.memPerFrame = (uint32_t)value;
    } else if (key == "min-mem-per-proc") {
      // TODO [Role 1]: Add power-of-2 and >= 64 validation
      config.minMemPerProc = (uint32_t)value;
    } else if (key == "max-mem-per-proc") {
      // TODO [Role 1]: Add power-of-2 and >= minMemPerProc validation
      config.maxMemPerProc = (uint32_t)value;
    }
  }

  // Validate MCO1 scheduler settings
  if (config.scheduler != "fcfs" && config.scheduler != "rr") {
    std::cout << "Error: scheduler must be fcfs or rr\n";
    return false;
  }

  if (config.numCPU < 1)
    config.numCPU = 1;
  if (config.numCPU > 128)
    config.numCPU = 128;
  if (config.quantumCycles < 1)
    config.quantumCycles = 1;
  if (config.batchProcessFreq < 1)
    config.batchProcessFreq = 1;
  if (config.minIns < 1)
    config.minIns = 1;
  if (config.maxIns < config.minIns)
    config.maxIns = config.minIns;

  // =========================================================================
  // TODO [Role 1]: Cross-Parameter Memory Bounds Validation
  // =========================================================================
  // - Ensure config.minMemPerProc >= 64
  // - Ensure config.maxMemPerProc >= config.minMemPerProc
  // - Ensure config.memPerFrame <= config.maxOverallMem
  // =========================================================================
  if (config.maxMemPerProc < config.minMemPerProc) {
    config.maxMemPerProc = config.minMemPerProc;
  }

  isInitialized = true;
  std::cout << "System initialized successfully with " << config.numCPU
            << " CPU(s) using " << config.scheduler << " scheduler.\n";
  std::cout << "Memory: " << config.maxOverallMem << " bytes physical RAM, "
            << config.memPerFrame << " bytes/frame ("
            << (config.memPerFrame > 0 ? (config.maxOverallMem / config.memPerFrame) : 0)
            << " total frames).\n";
  return true;
}
