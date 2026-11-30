#include "Initializer.h"
#include <fstream>
#include <iostream>
#include <sstream>

Initializer::Initializer() : isInitialized(false) {}

bool Initializer::isPowerOfTwo(uint32_t n) {
  return n > 0 && (n & (n - 1)) == 0; // QUICK MATHSSS!!!! RAHHHHHH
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

// Memory parameters must be a power of 2
static bool checkMemParam(const std::string &key, uint32_t value) {
  if (!Initializer::isPowerOfTwo(value) || value < 64 || value > 65536) {
    std::cout << "Error: " << key
              << " must be a power of 2 between 64 and 65536 (got " << value
              << ")\n";
    return false;
  }
  return true;
}

bool Initializer::loadConfig(const std::string &filepath) {
  std::ifstream file(filepath);
  if (!file.is_open()) {
    std::cout << "Error: could not open " << filepath << "\n";
    return false;
  }

  SystemConfig cfg = config;

  std::string line;
  while (std::getline(file, line)) {
    // Ignore anything after a '#'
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
      cfg.scheduler = valStr;
      continue;
    }

    long long value = 0;
    try {
      value = std::stoll(valStr);
    } catch (...) {
      std::cout << "Error: bad value for " << key << ": " << valStr << "\n";
      return false;
    }

    if (value < 0)
      value = 0;
    if (value > 4294967295LL)
      value = 4294967295LL;

    if (key == "num-cpu")
      cfg.numCPU = (int)value;
    else if (key == "quantum-cycles")
      cfg.quantumCycles = (uint32_t)value;
    else if (key == "batch-process-freq")
      cfg.batchProcessFreq = (uint32_t)value;
    else if (key == "min-ins")
      cfg.minIns = (uint32_t)value;
    else if (key == "max-ins")
      cfg.maxIns = (uint32_t)value;
    else if (key == "delay-per-exec" || key == "delays-per-exec")
      cfg.delayPerExec = (uint32_t)value;
    else if (key == "max-overall-mem")
      cfg.maxOverallMem = (uint32_t)value;
    else if (key == "mem-per-frame")
      cfg.memPerFrame = (uint32_t)value;
    else if (key == "min-mem-per-proc")
      cfg.minMemPerProc = (uint32_t)value;
    else if (key == "max-mem-per-proc")
      cfg.maxMemPerProc = (uint32_t)value;
  }

  if (cfg.scheduler != "fcfs" && cfg.scheduler != "rr") {
    std::cout << "Error: scheduler must be fcfs or rr\n";
    return false;
  }

  if (cfg.numCPU < 1)
    cfg.numCPU = 1;
  if (cfg.numCPU > 128)
    cfg.numCPU = 128;
  if (cfg.quantumCycles < 1)
    cfg.quantumCycles = 1;
  if (cfg.batchProcessFreq < 1)
    cfg.batchProcessFreq = 1;
  if (cfg.minIns < 1)
    cfg.minIns = 1;
  if (cfg.maxIns < cfg.minIns)
    cfg.maxIns = cfg.minIns;

  if (!checkMemParam("max-overall-mem", cfg.maxOverallMem) ||
      !checkMemParam("mem-per-frame", cfg.memPerFrame) ||
      !checkMemParam("min-mem-per-proc", cfg.minMemPerProc) ||
      !checkMemParam("max-mem-per-proc", cfg.maxMemPerProc))
    return false;

  if (cfg.memPerFrame > cfg.maxOverallMem) {
    std::cout << "Error: mem-per-frame cannot be larger than max-overall-mem\n";
    return false;
  }
  if (cfg.minMemPerProc > cfg.maxMemPerProc) {
    std::cout
        << "Error: min-mem-per-proc cannot be larger than max-mem-per-proc\n";
    return false;
  }

  config = cfg;
  isInitialized = true;
  std::cout << "System initialized successfully with " << config.numCPU
            << " CPU(s) using " << config.scheduler << " scheduler.\n";
  std::cout << "Memory: " << config.maxOverallMem << " bytes physical RAM, "
            << config.memPerFrame << " bytes/frame ("
            << (config.maxOverallMem / config.memPerFrame)
            << " total frames).\n";
  return true;
}
