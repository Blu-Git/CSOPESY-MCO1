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
    memory[varName] = 0;
    return 0;
  }
  return it->second;
}

void Process::setVariable(const std::string &varName, uint32_t value) {
  // =========================================================================
  // TODO [Role 2]: Enforce 64-Byte Symbol Table Segment Limit
  // =========================================================================
  // INSTRUCTIONS:
  // 1. Clamp value between [0, 65535] (uint16_t range).
  // 2. If varName already exists in the symbol table (memory map):
  //    - Update its value without counting as a new variable.
  // 3. If varName is a NEW variable:
  //    - Check if memory.size() >= MAX_SYMBOL_TABLE_VARS (32 variables).
  //    - If limit is reached: silently ignore this declaration per specification.
  //    - Otherwise: insert varName into memory map with the clamped value.
  // =========================================================================
  uint16_t clamped = static_cast<uint16_t>(std::min<uint32_t>(value, 65535));
  if (memory.count(varName)) {
    memory[varName] = clamped;
  } else {
    // TODO [Role 2]: Check memory.size() < MAX_SYMBOL_TABLE_VARS before inserting
    memory[varName] = clamped;
  }
}

bool Process::isAddressValid(uint32_t address) const {
  // Pre-implemented helper for Role 2: check if address is within process memory space
  return address < memorySize;
}

void Process::triggerViolation(uint32_t address) {
  // Pre-implemented helper for Role 2: records violation details and terminates process
  hasMemoryViolation = true;
  violationAddress = address;

  violationTime = Console::getTimestamp();
  state = ProcessState::FINISHED;

  std::ostringstream ss;
  ss << "MEMORY ACCESS VIOLATION at address 0x" << std::hex << address
     << " occurred at " << violationTime;
  addLog(ss.str());
}

uint16_t Process::readMemory(uint32_t address) {
  // =========================================================================
  // TODO [Role 2]: Virtual Memory Read Operation
  // =========================================================================
  // INSTRUCTIONS:
  // 1. Verify if address is valid using isAddressValid(address).
  //    If invalid: call triggerViolation(address) and return 0.
  // 2. Calculate the uint16 word index: wordIndex = address / 2.
  // 3. If wordIndex >= dataMemory.size(), return 0.
  // 4. Return dataMemory[wordIndex].
  // =========================================================================
  if (!isAddressValid(address)) {
    triggerViolation(address);
    return 0;
  }
  // Template stub: implement reading from dataMemory
  return 0;
}

bool Process::writeMemory(uint32_t address, uint16_t value) {
  // =========================================================================
  // TODO [Role 2]: Virtual Memory Write Operation
  // =========================================================================
  // INSTRUCTIONS:
  // 1. Verify if address is valid using isAddressValid(address).
  //    If invalid: call triggerViolation(address) and return false.
  // 2. Calculate the uint16 word index: wordIndex = address / 2.
  // 3. If wordIndex >= dataMemory.size(): resize dataMemory appropriately.
  // 4. Store value at dataMemory[wordIndex] and return true.
  // =========================================================================
  (void)value;
  if (!isAddressValid(address)) {
    triggerViolation(address);
    return false;
  }
  // Template stub: implement writing to dataMemory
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

// generateBlock(out, rng, procName, budget, depth)
// Appends EXACTLY 'budget' flat instructions to 'out'.
static void generateBlock(CommandList &out, std::mt19937 &rng,
                          const std::string &procName, uint32_t budget,
                          int depth) {
  while (budget > 0) {
    uint32_t roll = randRange(rng, 0, 99);
    bool canLoop = depth < MAX_FOR_DEPTH && budget >= 2;

    if (roll >= 93 && canLoop) {
      uint32_t repeats = randRange(rng, 2, budget < 4 ? budget : 4);
      uint32_t bodyBudget = randRange(rng, 1, budget / repeats);

      CommandList body;
      generateBlock(body, rng, procName, bodyBudget, depth + 1);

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
  // TODO [Role 2]: Generate Synthetic Process with Memory Instructions
  // =========================================================================
  // INSTRUCTIONS:
  // 1. Instantiate Process object with pid, name, and memSize.
  // 2. Randomly select total instruction count in [minIns, maxIns].
  // 3. Populate proc->commands with a random mix:
  //    - MCO1 instructions: PRINT, DECLARE, ADD, SUBTRACT, SLEEP, FOR (via generateBlock)
  //    - MO2 instructions: READ and WRITE with random 2-byte aligned addresses
  //      within [0, memSize - 1].
  // 4. Return the populated process shared_ptr.
  // =========================================================================
  if (minIns < 1)
    minIns = 1;
  if (maxIns < minIns)
    maxIns = minIns;

  std::string procName = name.empty() ? "p" + std::to_string(pid) : name;
  auto proc = std::make_shared<Process>(pid, procName, memSize);

  std::mt19937 rng(std::random_device{}() ^ (uint32_t)pid);
  uint32_t totalIns = randRange(rng, minIns, maxIns);

  // MCO1 random instruction block generation
  generateBlock(proc->commands, rng, procName, totalIns, 0);

  // TODO [Role 2]: Append or interleave random ReadCommand and WriteCommand instances

  return proc;
}
