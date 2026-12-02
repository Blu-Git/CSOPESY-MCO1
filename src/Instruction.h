#pragma once

#include <cstdint>
#include <memory>
#include <string>
#include <vector>

/**
 * @file Instruction.h
 * @brief Virtual Machine instruction set and script parser.
 * @author Role 2
 */

class Process; // Forward declaration to avoid circular include with ProcessModel.h

/**
 * @brief Base interface for all simulated CPU instructions.
 */
class ICommand {
public:
  virtual ~ICommand() = default;

  /**
   * @brief Executes the instruction on a specific CPU core for the given process.
   * @param proc Pointer to the executing process (PCB).
   * @param coreId The ID of the CPU core currently running this instruction [0, numCPU-1].
   * @param currentTick The current CPU scheduler tick count.
   */
  virtual void execute(Process *proc, int coreId, uint64_t currentTick) = 0;
};

// =============================================================================
// MCO1 Instructions (Fully Implemented)
// =============================================================================

/**
 * @brief PRINT(msg) or PRINT("prefix" + var): Appends a log line to process log.
 */
class PrintCommand : public ICommand {
public:
  PrintCommand(std::string prefix, std::string varName = "");
  void execute(Process *proc, int coreId, uint64_t currentTick) override;

private:
  std::string prefix;
  std::string varName;
};

/**
 * @brief DECLARE(var, value): Declares a uint16 variable in the 64-byte symbol table.
 */
class DeclareCommand : public ICommand {
public:
  DeclareCommand(std::string varName, uint16_t value);
  void execute(Process *proc, int coreId, uint64_t currentTick) override;

private:
  std::string varName;
  uint16_t value;
};

/**
 * @brief ADD(dest, op1, op2): Sums two operands (variables or literals) clamped to 65535.
 */
class AddCommand : public ICommand {
public:
  AddCommand(std::string destVar, std::string op1, std::string op2,
             bool op1IsVar, bool op2IsVar, uint16_t val1 = 0,
             uint16_t val2 = 0);
  void execute(Process *proc, int coreId, uint64_t currentTick) override;

private:
  std::string destVar;
  std::string op1Var, op2Var;
  bool op1IsVar, op2IsVar;
  uint16_t val1, val2;
};

/**
 * @brief SUBTRACT(dest, op1, op2): Subtracts op2 from op1 floored at 0.
 */
class SubtractCommand : public ICommand {
public:
  SubtractCommand(std::string destVar, std::string op1, std::string op2,
                  bool op1IsVar, bool op2IsVar, uint16_t val1 = 0,
                  uint16_t val2 = 0);
  void execute(Process *proc, int coreId, uint64_t currentTick) override;

private:
  std::string destVar;
  std::string op1Var, op2Var;
  bool op1IsVar, op2IsVar;
  uint16_t val1, val2;
};

/**
 * @brief SLEEP(ticks): Relinquishes CPU core for X scheduler ticks into waiting queue.
 */
class SleepCommand : public ICommand {
public:
  explicit SleepCommand(uint8_t ticks);
  void execute(Process *proc, int coreId, uint64_t currentTick) override;

private:
  uint8_t ticks;
};

/**
 * @brief FOR([body], repeats): Executes a block of instructions repeated N times.
 */
class ForCommand : public ICommand {
public:
  ForCommand(std::vector<std::shared_ptr<ICommand>> body, int repeats);
  void execute(Process *proc, int coreId, uint64_t currentTick) override;

private:
  std::vector<std::shared_ptr<ICommand>> body;
  int repeats;
};

// =============================================================================
// MO2 Instructions: Memory Access & Virtual Addressing (Role 2 Templates)
// =============================================================================

/**
 * @brief READ(var, memory_address): Retrieves uint16 value from virtual address into var.
 *
 * Example: READ my_var 0x1000
 * If address is uninitialized, returns 0.
 * If address is outside process virtual memory [0, memorySize-1], triggers memory access violation.
 */
class ReadCommand : public ICommand {
public:
  /**
   * @param varName Variable in symbol table to store the read uint16 value.
   * @param hexAddress Virtual memory address (e.g. 0x1000).
   */
  ReadCommand(std::string varName, uint32_t hexAddress);
  void execute(Process *proc, int coreId, uint64_t currentTick) override;

  uint32_t getAddress() const { return hexAddress; }
  const std::string &getVarName() const { return varName; }

private:
  std::string varName;
  uint32_t hexAddress;
};

/**
 * @brief WRITE(memory_address, value): Writes uint16 value to the specified virtual address.
 *
 * Example: WRITE 0x2000 42   or   WRITE 0x2000 varA
 * If address is outside process virtual memory [0, memorySize-1], triggers memory access violation.
 */
class WriteCommand : public ICommand {
public:
  /**
   * @param hexAddress Virtual memory address (e.g. 0x2000).
   * @param valOrVar String containing variable name or literal number string.
   * @param isVar True if operand is a variable lookup; false if literal.
   * @param literalVal Numeric uint16 value if isVar is false.
   */
  WriteCommand(uint32_t hexAddress, std::string valOrVar, bool isVar, uint16_t literalVal = 0);
  void execute(Process *proc, int coreId, uint64_t currentTick) override;

  uint32_t getAddress() const { return hexAddress; }
  bool getIsVar() const { return isVar; }

private:
  uint32_t hexAddress;
  std::string valOrVar;
  bool isVar;
  uint16_t literalVal;
};

// =============================================================================
// MO2 Script Parser (Role 2)
// =============================================================================

namespace InstructionParser {
  /**
   * @brief Helper function: splits a semicolon-delimited string of instructions.
   * Trims whitespace and excludes empty entries. Pre-implemented helper.
   *
   * @param script Raw semicolon-delimited script string.
   * @return std::vector<std::string> List of individual instruction string statements.
   */
  std::vector<std::string> tokenize(const std::string &script);

  /**
   * @brief Parses a string of 1 - 50 semicolon-separated instructions for "screen -c".
   *
   * Recognizes:
   *  - PRINT("text" + var) / PRINT("text")
   *  - DECLARE <var> <value>
   *  - ADD <dest> <op1> <op2>
   *  - SUBTRACT <dest> <op1> <op2>
   *  - SLEEP <ticks>
   *  - READ <var> <hex_address>
   *  - WRITE <hex_address> <value/var>
   *
   * @param script Semicolon-delimited instruction string.
   * @return std::vector<std::shared_ptr<ICommand>> Vector of instantiated command objects.
   * @throws std::runtime_error If token count is 0 or > 50, or syntax is invalid.
   */
  std::vector<std::shared_ptr<ICommand>> parseScript(const std::string &script);

  /**
   * @brief Helper function to parse a hexadecimal string (e.g. "0x1000", "0XFF", "100") into uint32_t.
   * @param str Hex string.
   * @param outAddr Destination uint32_t address.
   * @return true If parsing succeeded.
   * @return false If format is invalid.
   */
  bool parseHexAddress(const std::string &str, uint32_t &outAddr);
}
