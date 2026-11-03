#include "ProcessModel.h"
#include "Console.h"
#include "Instruction.h"
#include <algorithm>
#include <cstdint>
#include <memory>
#include <random>
#include <string>
#include <utility>
#include <vector>

static const int MAX_FOR_DEPTH = 3; // FOR can be nested up to 3 times
static const int VAR_POOL_SIZE = 3;
static const char* VAR_POOL[VAR_POOL_SIZE] = {"x", "y", "z"};

typedef std::vector<std::shared_ptr<ICommand>> CommandList;

static uint32_t randRange(std::mt19937& rng, uint32_t lo, uint32_t hi) {
    std::uniform_int_distribution<uint32_t> dist(lo, hi);
    return dist(rng);
}

static std::string randomVar(std::mt19937& rng) {
    return VAR_POOL[randRange(rng, 0, VAR_POOL_SIZE - 1)];
}

// ============================================================
// Process Constructor & Pre-Implemented Methods
// ============================================================
Process::Process(int pid, std::string name)
    : pid(pid), name(std::move(name)), createdAt(Console::getTimestamp()) {}

uint16_t Process::getVariable(const std::string& varName) {
    auto it = memory.find(varName);
    if (it == memory.end()) {
        memory[varName] = 0;
        return 0;
    }
    return it->second;
}

void Process::setVariable(const std::string& varName, uint32_t value) {
    memory[varName] = static_cast<uint16_t>(std::min<uint32_t>(value, 65535));
}

void Process::addLog(const std::string& logLine) {
    logs.push_back(logLine);
}

void Process::sleep(uint8_t ticks) {
    state = ProcessState::WAITING;
    sleepTicksRemaining = ticks;
}

bool Process::isFinished() const {
    return counter.load() >= static_cast<int>(commands.size());
}

// ------------------------------------------------------------
// generateBlock(out, rng, procName, budget, depth)
// Appends EXACTLY 'budget' flat instructions to 'out'.
// ------------------------------------------------------------
static void generateBlock(CommandList& out, std::mt19937& rng,
                          const std::string& procName, uint32_t budget,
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
            out.push_back(std::make_shared<SleepCommand>(
                (uint8_t)randRange(rng, 1, 5)));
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
            out.push_back(std::make_shared<PrintCommand>(
                "Hello world from " + procName + "!"));
            budget--;
        }
    }
}

// ============================================================
// Process::executeNext
// ============================================================
void Process::executeNext(int coreId, uint64_t currentTick) {
    int pc = counter.load();
    if (pc < (int)commands.size()) {
        commands[pc]->execute(this, coreId, currentTick);
        counter.fetch_add(1);
    }

    if (state != ProcessState::WAITING && counter.load() >= (int)commands.size())
        state = ProcessState::FINISHED;
}

// ============================================================
// Process::createRandomProcess
// Never returns nullptr
// ============================================================
std::shared_ptr<Process> Process::createRandomProcess(int pid,
                                                      const std::string& name,
                                                      uint32_t minIns,
                                                      uint32_t maxIns) {
    if (minIns < 1)
        minIns = 1;
    if (maxIns < minIns)
        maxIns = minIns;

    std::string procName = name.empty() ? "p" + std::to_string(pid) : name;
    std::shared_ptr<Process> proc = std::make_shared<Process>(pid, procName);

    std::mt19937 rng(std::random_device{}() ^ (uint32_t)pid);
    uint32_t totalIns = randRange(rng, minIns, maxIns);

    generateBlock(proc->commands, rng, procName, totalIns, 0);
    return proc;
}