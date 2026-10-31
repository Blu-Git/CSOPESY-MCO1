#pragma once

#include "Config.h"
#include <string>

// ============================================================
// Initializer.h  —  Role 1
// ============================================================
// Responsible for reading and validating config.txt.
// The 'initialize' command in main.cpp calls loadConfig(),
// which sets isInitialized = true on success.
//
// All other commands (except 'exit' and 'clear') must check
// getIsInitialized() before proceeding — this is the
// "initialize gatekeeper" requirement from the rubric.
// ============================================================

class Initializer {
public:
    Initializer();

    // --------------------------------------------------------
    // loadConfig(filepath)
    // Opens config.txt (or the given filepath), parses each
    // key-value pair, validates ranges, and populates the
    // internal SystemConfig struct.
    //
    // TODO (Role 1): Implement this function in Initializer.cpp
    //   Steps:
    //   1. Open the file; print an error and return false if it fails.
    //   2. Read line-by-line with std::getline.
    //   3. Strip '#' comments from each line.
    //   4. Use std::istringstream to extract key and value tokens.
    //   5. Call cleanToken() on value to remove surrounding quotes.
    //   6. Match each key and assign to the appropriate config field:
    //        "num-cpu"            → config.numCPU     (std::stoi)
    //        "scheduler"          → config.scheduler  (string, "fcfs" or "rr")
    //        "quantum-cycles"     → config.quantumCycles  (std::stoul)
    //        "batch-process-freq" → config.batchProcessFreq (std::stoul)
    //        "min-ins"            → config.minIns     (std::stoul)
    //        "max-ins"            → config.maxIns     (std::stoul)
    //        "delay-per-exec"     → config.delayPerExec (std::stoul)
    //   7. Clamp values to their rubric-specified ranges:
    //        numCPU:       [1, 128]
    //        quantumCycles: [1, UINT32_MAX]
    //        batchProcessFreq: [1, UINT32_MAX]
    //        minIns:       [1, UINT32_MAX]
    //        maxIns:       [minIns, UINT32_MAX]
    //   8. Set isInitialized = true.
    //   9. Print a confirmation: "System initialized successfully with X CPU(s) using Y scheduler."
    //  10. Return true.
    //
    // @param  filepath  Path to config file (default: "config.txt")
    // @return true if config was loaded successfully, false otherwise
    // --------------------------------------------------------
    bool loadConfig(const std::string& filepath = "config.txt");

    // --------------------------------------------------------
    // getConfig()
    // Returns a const reference to the loaded SystemConfig.
    // Only call this after loadConfig() returns true.
    // @return const reference to the SystemConfig struct
    // --------------------------------------------------------
    const SystemConfig& getConfig() const;

    // --------------------------------------------------------
    // getIsInitialized()
    // Returns true if loadConfig() has completed successfully.
    // Used by main.cpp as the initialize gatekeeper check.
    // @return bool — true if initialized
    // --------------------------------------------------------
    bool getIsInitialized() const;

private:
    SystemConfig config;
    bool isInitialized;

    // --------------------------------------------------------
    // cleanToken(str)  [PRE-IMPLEMENTED HELPER]
    // Strips surrounding double-quotes from a token.
    // Example: cleanToken("\"rr\"") → "rr"
    // @param  str  Raw token string from config file
    // @return Cleaned string without surrounding quotes
    // --------------------------------------------------------
    static std::string cleanToken(const std::string& str);
};
