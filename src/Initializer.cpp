#include "Initializer.h"
#include <iostream>
#include <fstream>
#include <sstream>
#include <algorithm>

// ============================================================
// Initializer.cpp  —  Role 1
// ============================================================

// PRE-IMPLEMENTED: Constructor
Initializer::Initializer() : isInitialized(false) {}

// PRE-IMPLEMENTED: cleanToken helper
// Strips surrounding double-quotes from a config value token.
// Example: "\"rr\"" becomes "rr"
std::string Initializer::cleanToken(const std::string& str) {
    std::string s = str;
    if (s.size() >= 2 && s.front() == '"' && s.back() == '"') {
        s = s.substr(1, s.size() - 2);
    }
    return s;
}

// PRE-IMPLEMENTED: getConfig and getIsInitialized
const SystemConfig& Initializer::getConfig() const {
    return config;
}

bool Initializer::getIsInitialized() const {
    return isInitialized;
}

// ============================================================
// TODO (Role 1): Implement loadConfig()
// See Initializer.h for the full step-by-step instructions.
//
// Skeleton provided below — fill in the logic between each comment.
// ============================================================
bool Initializer::loadConfig(const std::string& filepath) {

    // TODO Step 1: Open the file.
    // Use std::ifstream file(filepath).
    // If !file.is_open(), print an error message and return false.


    // TODO Step 2–6: Read line by line.
    // std::string line;
    // while (std::getline(file, line)) {
    //
    //     TODO Step 3: Strip '#' comments.
    //     size_t commentPos = line.find('#');
    //     if (commentPos != std::string::npos) line = line.substr(0, commentPos);
    //
    //     TODO Step 4: Extract key and value using std::istringstream.
    //     std::istringstream iss(line);
    //     std::string key, valStr;
    //     if (!(iss >> key)) continue;
    //     if (!(iss >> valStr)) continue;
    //
    //     TODO Step 5: Clean the value token.
    //     valStr = cleanToken(valStr);
    //
    //     TODO Step 6: Match key to config field.
    //     if (key == "num-cpu") config.numCPU = std::stoi(valStr);
    //     else if (key == "scheduler") config.scheduler = valStr;
    //     else if (key == "quantum-cycles") config.quantumCycles = std::stoul(valStr);
    //     else if (key == "batch-process-freq") config.batchProcessFreq = std::stoul(valStr);
    //     else if (key == "min-ins") config.minIns = std::stoul(valStr);
    //     else if (key == "max-ins") config.maxIns = std::stoul(valStr);
    //     else if (key == "delay-per-exec" || key == "delays-per-exec")
    //         config.delayPerExec = std::stoul(valStr);
    // }


    // TODO Step 7: Clamp values to rubric-specified valid ranges.
    // if (config.numCPU < 1) config.numCPU = 1;
    // if (config.numCPU > 128) config.numCPU = 128;
    // if (config.quantumCycles < 1) config.quantumCycles = 1;
    // if (config.batchProcessFreq < 1) config.batchProcessFreq = 1;
    // if (config.minIns < 1) config.minIns = 1;
    // if (config.maxIns < config.minIns) config.maxIns = config.minIns;


    // TODO Step 8–10: Set isInitialized = true, print confirmation, return true.
    // isInitialized = true;
    // std::cout << "System initialized successfully with " << config.numCPU
    //           << " CPU(s) using " << config.scheduler << " scheduler.\n";
    // return true;

    return false; // REMOVE THIS LINE after implementing the above
}
