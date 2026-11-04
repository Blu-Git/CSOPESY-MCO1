#pragma once

// Named ProcessModel.h (not Process.h) to
// avoid clashing with <process.h> on MinGW.

#include "Instruction.h"
#include <atomic>
#include <cstdint>
#include <memory>
#include <mutex>
#include <string>
#include <unordered_map>
#include <vector>

enum class ProcessState {
  READY,
  RUNNING,
  WAITING, // sleeping (SLEEP instruction)
  FINISHED
};

class Process {
public:
  int pid;
  std::string name;
  std::string createdAt;

  int coreId = -1; // -1 = not on a core
  ProcessState state = ProcessState::READY;
  int sleepTicksRemaining = 0;
  int quantumUsed = 0; // instructions run in the current RR quantum

  std::atomic<int> counter{0}; // program counter
  std::vector<std::shared_ptr<ICommand>> commands;
  std::unordered_map<std::string, uint16_t> memory; // variables

  std::vector<std::string> logs;
  mutable std::mutex logMtx; // cores write logs while process-smi reads them

  Process(int pid, std::string name);

  uint16_t getVariable(const std::string &varName); // undeclared -> 0
  void setVariable(const std::string &varName,
                   uint32_t value); // clamps to 65535
  void addLog(const std::string &logLine);
  std::vector<std::string> getLogs() const; // thread-safe copy
  void sleep(uint8_t ticks);
  bool isFinished() const;
  void executeNext(int coreId, uint64_t currentTick);

  static std::shared_ptr<Process> createRandomProcess(int pid,
                                                      const std::string &name,
                                                      uint32_t minIns,
                                                      uint32_t maxIns);
};
