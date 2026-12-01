#include "ProcessModel.h"
#include "Console.h"
#include "Instruction.h"
#include <algorithm>
#include <cstdint>
#include <memory>
#include <random>
#include <sstream>
#include <string>
#include <utility>
#include <vector>

static const int MAX_FOR_DEPTH = 3; // FOR can be nested up to 3 times
static const int VAR_POOL_SIZE = 3;
static const char *VAR_POOL[VAR_POOL_SIZE] = {"x", "y", "z"};

typedef std::vector<std::shared_ptr<ICommand>> CommandList;

static uint32_t randRange(std::mt19937 &rng, uint32_t lo, uint32_t hi) {
  std::uniform_int_distribution<uint32_t> dist(lo, hi);
  return dist(rng);
}

static std::string randomVar(std::mt19937 &rng) {
  return VAR_POOL[randRange(rng, 0, VAR_POOL_SIZE - 1)];
}

// Random 2-byte aligned address within [0, memSize - 1].
static uint32_t randomAddress(std::mt19937 &rng, uint32_t memSize) {
  uint32_t words = memSize / 2;
  if (words == 0)
    return 0;
  return randRange(rng, 0, words - 1) * 2;
}

// Helper to extract "HH:MM:SS" from Console::getTimestamp() ("MM/DD/YYYY HH:MM:SSAM/PM") (MO2)
static std::string makeClockTime() {
  std::string full = Console::getTimestamp();
  size_t space = full.find(' ');
  if (space == std::string::npos || full.size() < space + 9)
    return full;
  return full.substr(space + 1, 8);
}

// Process Constructor & Pre-Implemented Methods
Process::Process(int pid, std::string name, uint32_t memorySize)
    : pid(pid), name(std::move(name)), createdAt(Console::getTimestamp()),
      memorySize(memorySize) {
  // Initialize data memory words (each uint16 word is 2 bytes)
  if (memorySize > 0) {
    dataMemory.resize(memorySize / 2, 0);
  }
}

uint16_t Process::getVariable(const std::string &varName) {
  auto it = memory.find(varName);
  if (it == memory.end()) {
    // Undeclared variables read as 0 and are declared on first use,
    // subject to the 32-variable limit in setVariable().
    setVariable(varName, 0);
    return 0;
  }
  return it->second;
}

void Process::setVariable(const std::string &varName, uint32_t value) {
  // =========================================================================
  // Enforce 64-Byte Symbol Table Segment Limit
  // =========================================================================
  // 1. Clamp value between [0, 65535] (uint16_t range).
  // 2. Existing variable: update its value (does not count as a new variable).
  // 3. New variable: silently ignored once 32 variables are declared.
  // =========================================================================
  uint16_t clamped = static_cast<uint16_t>(std::min<uint32_t>(value, 65535));

  auto it = memory.find(varName);
  if (it != memory.end()) {
    it->second = clamped;
    return;
  }

  if (memory.size() >= MAX_SYMBOL_TABLE_VARS)
    return;

  memory[varName] = clamped;
}

bool Process::isAddressValid(uint32_t address) const {
  // Check if address is within process memory space [0, memorySize - 1]
  return address < memorySize;
}

void Process::triggerViolation(uint32_t address) {
  // Records violation details and terminates the process.
  // Other threads (screen -r, process-smi) check hasMemoryViolation first, so it
  // is set only after the address and time are complete, and state goes last so
  // the process never looks finished without the violation flag.
  violationAddress = address;
  violationTime = makeClockTime();

  std::ostringstream ss;
  ss << "MEMORY ACCESS VIOLATION at address 0x" << std::uppercase << std::hex
     << address << " occurred at " << violationTime;
  addLog(ss.str());

  hasMemoryViolation = true;
  state = ProcessState::FINISHED;
}

uint16_t Process::readMemory(uint32_t address) {
  // =========================================================================
  // Virtual Memory Read Operation
  // =========================================================================
  // Out of bounds: trigger a violation and return 0.
  // Uninitialized words read as 0 (dataMemory is zero-filled).
  // =========================================================================
  if (!isAddressValid(address)) {
    triggerViolation(address);
    return 0;
  }

  size_t wordIndex = address / 2;
  if (wordIndex >= dataMemory.size())
    return 0;
  return dataMemory[wordIndex];
}

bool Process::writeMemory(uint32_t address, uint16_t value) {
  // =========================================================================
  // Virtual Memory Write Operation
  // =========================================================================
  // Out of bounds: trigger a violation and return false.
  // =========================================================================
  if (!isAddressValid(address)) {
    triggerViolation(address);
    return false;
  }

  size_t wordIndex = address / 2;
  if (wordIndex >= dataMemory.size())
    dataMemory.resize(wordIndex + 1, 0);
  dataMemory[wordIndex] = value;
  return true;
}

void Process::addLog(const std::string &logLine) {
  std::lock_guard<std::mutex> lock(logMtx);
  logs.push_back(logLine);
}

std::vector<std::string> Process::getLogs() const {
  std::lock_guard<std::mutex> lock(logMtx);
  return logs;
}

void Process::sleep(uint8_t ticks) {
  state = ProcessState::WAITING;
  sleepTicksRemaining = ticks;
}

bool Process::isFinished() const {
  return state == ProcessState::FINISHED || counter.load() >= static_cast<int>(commands.size());
}

// generateBlock(out, rng, procName, memSize, budget, depth)
// Appends EXACTLY 'budget' flat instructions to 'out'.
static void generateBlock(CommandList &out, std::mt19937 &rng,
                          const std::string &procName, uint32_t memSize,
                          uint32_t budget, int depth) {
  while (budget > 0) {
    uint32_t roll = randRange(rng, 0, 99);
    bool canLoop = depth < MAX_FOR_DEPTH && budget >= 2;

    if (roll >= 93 && canLoop) {
      uint32_t repeats = randRange(rng, 2, budget < 4 ? budget : 4);
      uint32_t bodyBudget = randRange(rng, 1, budget / repeats);

      CommandList body;
      generateBlock(body, rng, procName, memSize, bodyBudget, depth + 1);

      for (uint32_t r = 0; r < repeats; r++)
        out.insert(out.end(), body.begin(), body.end());
      budget -= repeats * (uint32_t)body.size();
    } else if (roll >= 88 && roll < 93) {
      out.push_back(
          std::make_shared<SleepCommand>((uint8_t)randRange(rng, 1, 5)));
      budget--;
    } else if (roll >= 78 && roll < 88) {
      std::string v = randomVar(rng);
      out.push_back(std::make_shared<SubtractCommand>(
          v, v, "", true, false, 0, (uint16_t)randRange(rng, 1, 10)));
      budget--;
    } else if (roll >= 68 && roll < 78) {
      std::string v = randomVar(rng);
      out.push_back(std::make_shared<AddCommand>(
          v, v, "", true, false, 0, (uint16_t)randRange(rng, 1, 10)));
      budget--;
    } else if (roll >= 55 && roll < 68) {
      out.push_back(std::make_shared<DeclareCommand>(
          randomVar(rng), (uint16_t)randRange(rng, 0, 100)));
      budget--;
    } else if (roll >= 40 && roll < 55) {
      // WRITE <address> <variable or literal>
      uint32_t address = randomAddress(rng, memSize);
      if (randRange(rng, 0, 1) == 0) {
        out.push_back(std::make_shared<WriteCommand>(address, randomVar(rng),
                                                     true));
      } else {
        out.push_back(std::make_shared<WriteCommand>(
            address, "", false, (uint16_t)randRange(rng, 0, 100)));
      }
      budget--;
    } else if (roll >= 25 && roll < 40) {
      // READ <variable> <address>
      out.push_back(std::make_shared<ReadCommand>(
          randomVar(rng), randomAddress(rng, memSize)));
      budget--;
    } else {
      out.push_back(
          std::make_shared<PrintCommand>("Hello world from " + procName + "!"));
      budget--;
    }
  }
}

// Process::executeNext
void Process::executeNext(int coreId, uint64_t currentTick) {
  if (isFinished() || state == ProcessState::WAITING)
    return;

  int pc = counter.load();
  if (pc < static_cast<int>(commands.size())) {
    commands[pc]->execute(this, coreId, currentTick);

    // A faulting instruction ends the process (state is already FINISHED);
    // the counter stays on the instruction that caused it.
    if (hasMemoryViolation)
      return;

    counter.fetch_add(1);
  }

  if (state != ProcessState::WAITING && counter.load() >= static_cast<int>(commands.size()))
    state = ProcessState::FINISHED;
}

// Process::createRandomProcess
std::shared_ptr<Process> Process::createRandomProcess(int pid,
                                                      const std::string &name,
                                                      uint32_t minIns,
                                                      uint32_t maxIns,
                                                      uint32_t memSize) {
  // =========================================================================
  // Generate Synthetic Process with Memory Instructions
  // =========================================================================
  // Mix of PRINT, DECLARE, ADD, SUBTRACT, SLEEP, FOR (unrolled), READ and
  // WRITE. READ/WRITE use random 2-byte aligned addresses in [0, memSize - 1],
  // so generated processes never trigger a violation. Never returns nullptr.
  // =========================================================================
  if (minIns < 1)
    minIns = 1;
  if (maxIns < minIns)
    maxIns = minIns;
  if (memSize < 64)
    memSize = 64;

  std::string procName = name.empty() ? "p" + std::to_string(pid) : name;
  auto proc = std::make_shared<Process>(pid, procName, memSize);

  std::mt19937 rng(std::random_device{}() ^ (uint32_t)pid);
  uint32_t totalIns = randRange(rng, minIns, maxIns);

  // Random instruction block generation (MCO1 + MO2 READ/WRITE)
  generateBlock(proc->commands, rng, procName, memSize, totalIns, 0);

  return proc;
}
