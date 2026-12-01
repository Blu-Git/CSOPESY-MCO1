#pragma once

// Named ProcessModel.h (not Process.h) to avoid clashing with <process.h> on MinGW.

#include "Instruction.h"
#include <atomic>
#include <cstdint>
#include <memory>
#include <mutex>
#include <string>
#include <unordered_map>
#include <vector>

/**
 * @file ProcessModel.h
 * @brief Process Control Block (PCB) representation and virtual memory addressing.
 * @author Role 2
 */

enum class ProcessState {
  READY,
  RUNNING,
  WAITING,  // Sleeping (SLEEP instruction)
  FINISHED  // Completed or terminated due to memory access violation
};

class Process {
public:
  // ==========================================
  // Basic Process Metadata (MCO1)
  // ==========================================
  int pid;
  std::string name;
  std::string createdAt;

  // ==========================================
  // CPU Scheduling & Execution State (MCO1)
  // ==========================================
  int coreId = -1;              // -1 = not assigned to any CPU core
  ProcessState state = ProcessState::READY;
  int sleepTicksRemaining = 0;
  int quantumUsed = 0;          // Instructions executed in current Round Robin quantum

  std::atomic<int> counter{0};  // Program Counter (index of next instruction)
  std::vector<std::shared_ptr<ICommand>> commands;

  // ==========================================
  // Symbol Table Segment (Page 0)
  // Fixed size: 64 bytes. Holds max 32 uint16 variables.
  // ==========================================
  static constexpr size_t MAX_SYMBOL_TABLE_VARS = 32;
  std::unordered_map<std::string, uint16_t> memory;

  // ==========================================
  // MO2: Virtual Memory Addressing
  // ==========================================
  uint32_t memorySize = 64;     // Total allocated virtual memory in bytes (power of 2, >= 64)
  int pageCount = 1;            // memorySize / memPerFrame

  // Access Violation Diagnostics
  std::atomic<bool> hasMemoryViolation{false}; // set last in triggerViolation()
  std::string violationTime = "";    // Timestamp "HH:MM:SS" when violation occurred
  uint32_t violationAddress = 0;     // Out-of-bounds address accessed

  // Data memory storage for READ and WRITE instructions
  // Represented as uint16 words (wordIndex = address / 2)
  std::vector<uint16_t> dataMemory;

  // ==========================================
  // Thread-Safe Execution Logs (MCO1)
  // ==========================================
  std::vector<std::string> logs;
  mutable std::mutex logMtx;

  /**
   * @brief Constructs a new process PCB.
   * @param pid Unique process identifier.
   * @param name Process name.
   * @param memorySize Allocated virtual memory in bytes (power of 2, >= 64 bytes).
   */
  Process(int pid, std::string name, uint32_t memorySize = 64);

  // Symbol table methods
  uint16_t getVariable(const std::string &varName);
  void setVariable(const std::string &varName, uint32_t value);

  // Thread-safe logging
  void addLog(const std::string &logLine);
  std::vector<std::string> getLogs() const;

  // Process state transitions
  void sleep(uint8_t ticks);
  bool isFinished() const;
  void executeNext(int coreId, uint64_t currentTick);

  // ==========================================
  // MO2: Memory Access Methods
  // ==========================================

  /**
   * @brief Checks if a virtual memory address falls within [0, memorySize-1].
   * @param address Virtual byte address.
   * @return true If address is within valid range.
   * @return false If address is out of bounds.
   */
  bool isAddressValid(uint32_t address) const;

  /**
   * @brief Flags this process as crashed due to a memory access violation.
   * Sets hasMemoryViolation = true, records current time "HH:MM:SS",
   * records the invalid address, and transitions state to FINISHED.
   * @param address The invalid out-of-bounds address accessed.
   */
  void triggerViolation(uint32_t address);

  /**
   * @brief Reads a uint16 value from virtual memory address.
   * If address is uninitialized, returns 0.
   * If address is out of bounds, calls triggerViolation() and returns 0.
   * @param address Virtual memory address.
   * @return uint16_t Stored value or 0 on error/uninitialized.
   */
  uint16_t readMemory(uint32_t address);

  /**
   * @brief Writes a uint16 value to virtual memory address.
   * If address is out of bounds, calls triggerViolation() and returns false.
   * @param address Virtual memory address.
   * @param value uint16 value to store.
   * @return true If write succeeded.
   * @return false If access violation occurred.
   */
  bool writeMemory(uint32_t address, uint16_t value);

  /**
   * @brief Factory method generating a random process with synthetic instructions.
   * Instructions include PRINT, DECLARE, ADD, SUBTRACT, SLEEP, FOR, READ, and WRITE.
   * @param pid Unique process ID.
   * @param name Process name.
   * @param minIns Minimum instruction count.
   * @param maxIns Maximum instruction count.
   * @param memSize Total allocated memory size in bytes (power of 2, >= 64).
   * @return std::shared_ptr<Process> Newly created process object.
   */
  static std::shared_ptr<Process> createRandomProcess(int pid,
                                                      const std::string &name,
                                                      uint32_t minIns,
                                                      uint32_t maxIns,
                                                      uint32_t memSize = 64);
};
