#include "Instruction.h"
#include "ProcessModel.h"
#include <algorithm>
#include <cctype>
#include <chrono>
#include <ctime>
#include <iomanip>
#include <iostream>
#include <sstream>
#include <stdexcept>

// Helper to format log timestamp (MCO1)
static std::string makeLogPrefix(int coreId) {
  auto now = std::chrono::system_clock::now();
  std::time_t t = std::chrono::system_clock::to_time_t(now);
  // localtime() shares one static buffer, so cores printing at the same time
  // (or Console::getTimestamp) could corrupt each other; use the thread-safe form.
  std::tm tm_info{};
#if defined(_WIN32) || defined(_WIN64)
  localtime_s(&tm_info, &t);
#else
  localtime_r(&t, &tm_info);
#endif
  char buf[32];
  std::strftime(buf, sizeof(buf), "(%m/%d/%Y %I:%M:%S%p)", &tm_info);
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
// MO2 Command Implementations (Role 2)
// =============================================================================

ReadCommand::ReadCommand(std::string varName, uint32_t hexAddress)
    : varName(std::move(varName)), hexAddress(hexAddress) {}

void ReadCommand::execute(Process *proc, int /*coreId*/, uint64_t /*currentTick*/) {
  uint16_t value = proc->readMemory(hexAddress);

  // An out-of-range address already shut the process down; nothing to store.
  if (proc->hasMemoryViolation)
    return;

  proc->setVariable(varName, value);
}

WriteCommand::WriteCommand(uint32_t hexAddress, std::string valOrVar, bool isVar, uint16_t literalVal)
    : hexAddress(hexAddress), valOrVar(std::move(valOrVar)), isVar(isVar), literalVal(literalVal) {}

void WriteCommand::execute(Process *proc, int /*coreId*/, uint64_t /*currentTick*/) {
  uint16_t value = isVar ? proc->getVariable(valOrVar) : literalVal;

  // An out-of-range address makes writeMemory() call triggerViolation().
  proc->writeMemory(hexAddress, value);
}

// =============================================================================
// MO2 Script Parser Helpers (Role 2)
// =============================================================================

// One ADD / SUBTRACT / WRITE operand: either a variable name or a uint16 literal.
struct Operand {
  std::string name;
  bool isVar = false;
  uint16_t value = 0;
};

static std::string trim(const std::string &str) {
  size_t first = str.find_first_not_of(" \t\r\n");
  if (first == std::string::npos)
    return "";
  size_t last = str.find_last_not_of(" \t\r\n");
  return str.substr(first, last - first + 1);
}

static std::vector<std::string> splitWords(const std::string &str) {
  std::vector<std::string> words;
  std::istringstream iss(str);
  std::string word;
  while (iss >> word)
    words.push_back(word);
  return words;
}

// Variable names: a letter or '_' first, then letters, digits or '_'.
static bool isIdentifier(const std::string &str) {
  if (str.empty())
    return false;
  if (!std::isalpha((unsigned char)str[0]) && str[0] != '_')
    return false;
  for (char c : str)
    if (!std::isalnum((unsigned char)c) && c != '_')
      return false;
  return true;
}

// Decimal literal, clamped to [0, 65535] (uint16 range).
static bool parseUint16(const std::string &str, uint16_t &out) {
  if (str.empty())
    return false;
  uint32_t value = 0;
  for (char c : str) {
    if (!std::isdigit((unsigned char)c))
      return false;
    value = value * 10 + (uint32_t)(c - '0');
    if (value > 65535)
      value = 65535;
  }
  out = static_cast<uint16_t>(value);
  return true;
}

static bool parseOperand(const std::string &word, Operand &out) {
  if (isIdentifier(word)) {
    out.name = word;
    out.isVar = true;
    return true;
  }
  out.name = "";
  out.isVar = false;
  return parseUint16(word, out.value);
}

// PRINT("text") or PRINT("text" + var). Returns nullptr on a syntax error.
static std::shared_ptr<ICommand> parsePrint(const std::string &token) {
  std::string rest = trim(token.substr(5)); // skip "PRINT"
  if (rest.size() < 2 || rest.front() != '(' || rest.back() != ')')
    return nullptr;

  std::string inner = trim(rest.substr(1, rest.size() - 2));
  if (inner.empty() || inner[0] != '"')
    return nullptr;

  size_t closeQuote = inner.find('"', 1);
  if (closeQuote == std::string::npos)
    return nullptr;

  std::string prefix = inner.substr(1, closeQuote - 1);
  std::string tail = trim(inner.substr(closeQuote + 1));
  if (tail.empty())
    return std::make_shared<PrintCommand>(prefix);

  if (tail[0] != '+')
    return nullptr;
  std::string varName = trim(tail.substr(1));
  if (!isIdentifier(varName))
    return nullptr;
  return std::make_shared<PrintCommand>(prefix, varName);
}

// Parses one statement. Returns nullptr on a syntax error.
static std::shared_ptr<ICommand> parseStatement(const std::string &token) {
  if (token.rfind("PRINT", 0) == 0)
    return parsePrint(token);

  // Accept both "READ x 0x10" and "READ(x, 0x10)".
  std::string spaced = token;
  for (char &c : spaced) {
    if (c == '(' || c == ')' || c == ',')
      c = ' ';
  }
  std::vector<std::string> words = splitWords(spaced);
  if (words.empty())
    return nullptr;

  const std::string &mnemonic = words[0];

  if (mnemonic == "DECLARE") {
    uint16_t value = 0;
    if (words.size() != 3 || !isIdentifier(words[1]) ||
        !parseUint16(words[2], value))
      return nullptr;
    return std::make_shared<DeclareCommand>(words[1], value);
  }

  if (mnemonic == "ADD" || mnemonic == "SUBTRACT") {
    Operand op1, op2;
    if (words.size() != 4 || !isIdentifier(words[1]) ||
        !parseOperand(words[2], op1) || !parseOperand(words[3], op2))
      return nullptr;
    if (mnemonic == "ADD")
      return std::make_shared<AddCommand>(words[1], op1.name, op2.name,
                                          op1.isVar, op2.isVar, op1.value,
                                          op2.value);
    return std::make_shared<SubtractCommand>(words[1], op1.name, op2.name,
                                             op1.isVar, op2.isVar, op1.value,
                                             op2.value);
  }

  if (mnemonic == "SLEEP") {
    uint16_t ticks = 0;
    if (words.size() != 2 || !parseUint16(words[1], ticks))
      return nullptr;
    // SleepCommand takes a uint8_t, so clamp to 255.
    return std::make_shared<SleepCommand>(
        static_cast<uint8_t>(std::min<uint16_t>(ticks, 255)));
  }

  if (mnemonic == "READ") {
    uint32_t address = 0;
    if (words.size() != 3 || !isIdentifier(words[1]) ||
        !InstructionParser::parseHexAddress(words[2], address))
      return nullptr;
    return std::make_shared<ReadCommand>(words[1], address);
  }

  if (mnemonic == "WRITE") {
    uint32_t address = 0;
    Operand value;
    if (words.size() != 3 ||
        !InstructionParser::parseHexAddress(words[1], address) ||
        !parseOperand(words[2], value))
      return nullptr;
    return std::make_shared<WriteCommand>(address, value.name, value.isVar,
                                          value.value);
  }

  return nullptr;
}

// =============================================================================
// MO2 Script Parser (Role 2)
// =============================================================================

namespace InstructionParser {

  bool parseHexAddress(const std::string &str, uint32_t &outAddr) {
    // Parses hex strings like "0x1000", "0XFF" or "1000" (at most 8 hex digits).
    size_t start = 0;
    if (str.size() >= 2 && str[0] == '0' && (str[1] == 'x' || str[1] == 'X'))
      start = 2;
    if (start >= str.size() || str.size() - start > 8)
      return false;

    uint32_t value = 0;
    for (size_t i = start; i < str.size(); i++) {
      char c = str[i];
      uint32_t digit = 0;
      if (c >= '0' && c <= '9')
        digit = (uint32_t)(c - '0');
      else if (c >= 'a' && c <= 'f')
        digit = (uint32_t)(c - 'a' + 10);
      else if (c >= 'A' && c <= 'F')
        digit = (uint32_t)(c - 'A' + 10);
      else
        return false;
      value = (value << 4) | digit;
    }
    outAddr = value;
    return true;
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
    std::vector<std::shared_ptr<ICommand>> commands;
    std::vector<std::string> tokens = tokenize(script);

    if (tokens.empty() || tokens.size() > 50) {
      throw std::runtime_error("invalid command");
    }

    for (const std::string &token : tokens) {
      std::shared_ptr<ICommand> cmd = parseStatement(token);
      if (cmd == nullptr) {
        throw std::runtime_error("invalid command");
      }
      commands.push_back(cmd);
    }
    return commands;
  }
}
