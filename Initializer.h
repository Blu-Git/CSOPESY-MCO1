#pragma once
#include <string>

// Structure that holds the settings read from config.txt.
// Variables are initialized with default values in case the config file is missing or incomplete.
struct SystemConfig {
    int numCPU = 1;
    std::string scheduler = "fcfs";
    int quantumCycles = 1;
    int batchProcessFreq = 1;
    int minIns = 1;
    int maxIns = 10;
    int delayPerExec = 0;
};

class Initializer {
private:
    SystemConfig config;
    bool isInitialized;

public:
    // Constructor
    Initializer();
    
    // The main function called 
    void start();
    
    // A getter
    SystemConfig getConfig() const;
    
    // Checks if the system has been initialized
    bool getIsInitialized() const;
};