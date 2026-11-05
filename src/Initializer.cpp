#include "Initializer.h"
#include <fstream>
#include <iostream>
#include <sstream>

Initializer::Initializer() : isInitialized(false) {}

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
      config.scheduler = valStr;
      continue;
    }

    // stoll handles big numbers like 4294967296 for windows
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
  }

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

  isInitialized = true;
  std::cout << "System initialized successfully with " << config.numCPU
            << " CPU(s) using " << config.scheduler << " scheduler.\n";
  return true;
}
