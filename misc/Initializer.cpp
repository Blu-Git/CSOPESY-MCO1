#include "Initializer.h"
#include <iostream>
#include <fstream>
#include <sstream>

// Constructor sets the initial state
Initializer::Initializer() : isInitialized(false) {}

void Initializer::start() {
    std::cout << "initialize command recognized. Doing something.\n";
    
    // Open the configuration file
    std::ifstream configFile("config.txt");
    
    // Error handling if the file doesn't exist
    if (!configFile.is_open()) {
        std::cout << "Error: config.txt not found. Please ensure the file is in the same directory.\n";
        return;
    }

    std::string line;
    // Read the file line by line
    while (std::getline(configFile, line)) {
        std::istringstream iss(line);
        std::string key;
        
        // Basic parsing logic: Assuming the file format is "key value" (e.g., "num-cpu 4")
        if (iss >> key) {
            if (key == "num-cpu") iss >> config.numCPU;
            else if (key == "scheduler") iss >> config.scheduler;
            else if (key == "quantum-cycles") iss >> config.quantumCycles;
            else if (key == "batch-process-freq") iss >> config.batchProcessFreq;
            else if (key == "min-ins") iss >> config.minIns;
            else if (key == "max-ins") iss >> config.maxIns;
            else if (key == "delay-per-exec") iss >> config.delayPerExec;
        }
    }
    
    configFile.close();
    isInitialized = true;
    
    // Confirmation output
    std::cout << "System initialized successfully.\n";
    std::cout << "[DEBUG] Loaded " << config.numCPU << " CPUs using the " << config.scheduler << " scheduler.\n";
}

SystemConfig Initializer::getConfig() const {
    return config;
}

bool Initializer::getIsInitialized() const {
    return isInitialized;
}