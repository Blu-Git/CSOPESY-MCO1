#include "Instruction.h"
#include "ProcessModel.h"
#include <algorithm>
#include <chrono>
#include <ctime>
#include <iomanip>
#include <iostream>
#include <sstream>

// Helper to format log timestamp (MCO1)
static std::string makeLogPrefix(int coreId) {
  auto now = std::chrono::system_clock::now();
  std::time_t t = std::chrono::system_clock::to_time_t(now);
  std::tm *tm_info = std::localtime(&t);
  char buf[32];
  std::strftime(buf, sizeof(buf), "(%m/%d/%Y %I:%M:%S%p)", tm_info);
  std::ostringstream ss;
  ss << buf << " Core:" << coreId << " ";
  return ss.str();
}

// =============================================================================
// MCO1 Command Implementations (Fully Implemented)
// =============================================================================

PrintCommand::PrintCommand(std::string prefix, std::string varName)
    : prefix(std::move(prefix)), varName(std::move(varName)) {}

void PrintCommand::execute(Process *proc, int coreId, uint64_t /*currentTick*/) {
  std::ostringstream ss;
  ss << makeLogPrefix(coreId) << "\"" << prefix;
  if (!varName.empty()) {
    ss << proc->getVariable(varName);
  }
  ss << "\"";
  proc->addLog(ss.str());
}

DeclareCommand::DeclareCommand(std::string varName, uint16_t value)
    : varName(std::move(varName)), value(value) {}

void DeclareCommand::execute(Process *proc, int /*coreId*/, uint64_t /*currentTick*/) {
  proc->setVariable(varName, value);
}

AddCommand::AddCommand(std::string destVar, std::string op1, std::string op2,
                       bool op1IsVar, bool op2IsVar, uint16_t val1, uint16_t val2)
    : destVar(std::move(destVar)), op1Var(std::move(op1)), op2Var(std::move(op2)),
      op1IsVar(op1IsVar), op2IsVar(op2IsVar), val1(val1), val2(val2) {}

void AddCommand::execute(Process *proc, int /*coreId*/, uint64_t /*currentTick*/) {
  uint32_t v1 = op1IsVar ? proc->getVariable(op1Var) : val1;
  uint32_t v2 = op2IsVar ? proc->getVariable(op2Var) : val2;
  uint32_t result = v1 + v2;
  if (result > 65535)
    result = 65535;
  proc->setVariable(destVar, result);
}

SubtractCommand::SubtractCommand(std::string destVar, std::string op1, std::string op2,
                                 bool op1IsVar, bool op2IsVar, uint16_t val1, uint16_t val2)
    : destVar(std::move(destVar)), op1Var(std::move(op1)), op2Var(std::move(op2)),
      op1IsVar(op1IsVar), op2IsVar(op2IsVar), val1(val1), val2(val2) {}

void SubtractCommand::execute(Process *proc, int /*coreId*/, uint64_t /*currentTick*/) {
  int32_t v1 = op1IsVar ? proc->getVariable(op1Var) : val1;
  int32_t v2 = op2IsVar ? proc->getVariable(op2Var) : val2;
  int32_t result = v1 - v2;
  if (result < 0)
    result = 0;
  proc->setVariable(destVar, static_cast<uint32_t>(result));
}

SleepCommand::SleepCommand(uint8_t ticks) : ticks(ticks) {}

void SleepCommand::execute(Process *proc, int /*coreId*/, uint64_t /*currentTick*/) {
  proc->sleep(ticks);
}

ForCommand::ForCommand(std::vector<std::shared_ptr<ICommand>> body, int repeats)
    : body(std::move(body)), repeats(repeats) {}

void ForCommand::execute(Process *proc, int coreId, uint64_t currentTick) {
  for (int r = 0; r < repeats; r++) {
    if (proc->state == ProcessState::WAITING || proc->hasMemoryViolation)
      break;
    for (auto &cmd : body) {
      if (proc->state == ProcessState::WAITING || proc->hasMemoryViolation)
        break;
      cmd->execute(proc, coreId, currentTick);
    }
  }
}

// =============================================================================
// MO2 Command Templates (Role 2)
// =============================================================================

ReadCommand::ReadCommand(std::string varName, uint32_t hexAddress)
    : varName(std::move(varName)), hexAddress(hexAddress) {}

void ReadCommand::execute(Process *proc, int /*coreId*/, uint64_t /*currentTick*/) {
  // =========================================================================
  // TODO [Role 2]: Implement ReadCommand execution
  // =========================================================================
  // PARAMETERS:
  //  - proc: Pointer to current process executing on CPU core
  //  - coreId: ID of CPU core executing this instruction
  //  - currentTick: Current scheduler cycle
  //
  // INSTRUCTIONS:
  //  1. Call proc->readMemory(hexAddress) to retrieve the uint16 stored at hexAddress.
  //  2. If proc->hasMemoryViolation is true (address was out of range [0, memorySize-1]):
  //     - Stop execution immediately and return.
  //  3. Otherwise:
  //     - Store the retrieved value into the symbol table: proc->setVariable(varName, val).
  // =========================================================================
  (void)proc;
  // Template stub: implement reading from proc->readMemory(hexAddress)
}

WriteCommand::WriteCommand(uint32_t hexAddress, std::string valOrVar, bool isVar, uint16_t literalVal)
    : hexAddress(hexAddress), valOrVar(std::move(valOrVar)), isVar(isVar), literalVal(literalVal) {}

void WriteCommand::execute(Process *proc, int /*coreId*/, uint64_t /*currentTick*/) {
  // =========================================================================
  // TODO [Role 2]: Implement WriteCommand execution
  // =========================================================================
  // PARAMETERS:
  //  - proc: Pointer to current process executing on CPU core
  //  - coreId: ID of CPU core executing this instruction
  //  - currentTick: Current scheduler cycle
  //
  // INSTRUCTIONS:
  //  1. Determine the uint16 value to write:
  //     - If isVar is true, lookup variable value via proc->getVariable(valOrVar).
  //     - If isVar is false, use literalVal.
  //  2. Call proc->writeMemory(hexAddress, value).
  //  3. If out of bounds, writeMemory will automatically call proc->triggerViolation(hexAddress).
  // =========================================================================
  (void)proc;
  // Template stub: implement writing to proc->writeMemory(hexAddress, value)
}

// =============================================================================
// MO2 Script Parser Templates & Helpers (Role 2)
// =============================================================================

namespace InstructionParser {

  bool parseHexAddress(const std::string &str, uint32_t &outAddr) {
    // Pre-implemented helper for Role 2: parses hex strings like "0x1000" or "1000"
    try {
      outAddr = static_cast<uint32_t>(std::stoul(str, nullptr, 16));
      return true;
    } catch (...) {
      return false;
    }
  }

  std::vector<std::string> tokenize(const std::string &script) {
    // Pre-implemented helper for Role 2: splits string by ';' and trims whitespace
    std::vector<std::string> tokens;
    std::stringstream ss(script);
    std::string item;
    while (std::getline(ss, item, ';')) {
      size_t first = item.find_first_not_of(" \t\r\n");
      if (first == std::string::npos)
        continue;
      size_t last = item.find_last_not_of(" \t\r\n");
      tokens.push_back(item.substr(first, last - first + 1));
    }
    return tokens;
  }

  std::vector<std::shared_ptr<ICommand>> parseScript(const std::string &script) {
    // =========================================================================
    // TODO [Role 2]: Parse Semicolon-Separated Script into ICommand objects
    // =========================================================================
    // PARAMETERS:
    //  - script: Raw semicolon-delimited string (e.g. "DECLARE a 10; WRITE 0x50 a;")
    //
    // RETURN VALUE:
    //  - std::vector<std::shared_ptr<ICommand>>: List of parsed instruction objects
    //
    // INSTRUCTIONS:
    //  1. Call tokenize(script) to obtain individual statement tokens.
    //  2. Validate token count: rubric specifies 1 to 50 instructions.
    //     If tokens.empty() or tokens.size() > 50, throw std::runtime_error("invalid command").
    //  3. For each token:
    //     - Identify instruction mnemonic: PRINT, DECLARE, ADD, SUBTRACT, SLEEP, READ, WRITE.
    //     - Parse operands (variable names, literals, or hex addresses via parseHexAddress).
    //     - Instantiate the corresponding command class (e.g. std::make_shared<ReadCommand>(...)).
    //     - Push to commands list.
    //  4. Return list of commands.
    // =========================================================================
    std::vector<std::shared_ptr<ICommand>> commands;
    std::vector<std::string> tokens = tokenize(script);

    if (tokens.empty() || tokens.size() > 50) {
      throw std::runtime_error("invalid command");
    }

    // Template stub: return empty list until commands are parsed by Role 2
    return commands;
  }
}
