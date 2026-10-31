#include "ProcessModel.h"
#include "Console.h"
#include <random>
#include <algorithm>

// ============================================================
// ProcessModel.cpp  —  Role 2
// ============================================================
// Implements Process member functions.
// Pre-implemented helpers: constructor, getVariable, setVariable,
//   addLog, sleep, isFinished.
// TODO stubs: executeNext, createRandomProcess.
// ============================================================


// ============================================================
// PRE-IMPLEMENTED: Constructor
// Sets pid, name, and records creation timestamp.
// ============================================================
Process::Process(int pid, std::string name)
    : pid(pid), name(std::move(name)), createdAt(Console::getTimestamp()) {}


// ============================================================
// PRE-IMPLEMENTED: getVariable
// Returns 0 and auto-initializes the variable if not found.
// This satisfies the rubric requirement that variables referenced
// in ADD/SUBTRACT before DECLARE default to 0.
// ============================================================
uint16_t Process::getVariable(const std::string& varName) {
    auto it = memory.find(varName);
    if (it == memory.end()) {
        memory[varName] = 0; // Auto-declare to 0
        return 0;
    }
    return it->second;
}


// ============================================================
// PRE-IMPLEMENTED: setVariable
// Clamps value to [0, 65535] before storing as uint16_t.
// ============================================================
void Process::setVariable(const std::string& varName, uint32_t value) {
    if (value > 65535) value = 65535;
    memory[varName] = static_cast<uint16_t>(value);
}


// ============================================================
// PRE-IMPLEMENTED: addLog
// Thread-safety note: logs is not mutex-protected here; the
// coreWorker runs one process per core, so concurrent writes
// to the same process's logs don't happen in practice.
// ============================================================
void Process::addLog(const std::string& logLine) {
    logs.push_back(logLine);
}


// ============================================================
// PRE-IMPLEMENTED: sleep
// Sets the process into WAITING state with a tick countdown.
// ============================================================
void Process::sleep(uint8_t ticks) {
    sleepTicksRemaining = static_cast<int>(ticks);
    state = ProcessState::WAITING;
}


// ============================================================
// PRE-IMPLEMENTED: isFinished
// ============================================================
bool Process::isFinished() const {
    return counter.load() >= static_cast<int>(commands.size());
}


// ============================================================
// TODO (Role 2): Implement executeNext()
// Executes the instruction at the current program counter
// and advances it. Marks process FINISHED when done.
//
// Steps:
//   int pc = counter.load();
//   if (pc < (int)commands.size()) {
//       commands[pc]->execute(this, coreId, currentTick);
//       counter.fetch_add(1);
//       if (counter.load() >= (int)commands.size()) {
//           state = ProcessState::FINISHED;
//       }
//   } else {
//       state = ProcessState::FINISHED;
//   }
// ============================================================
void Process::executeNext(int coreId, uint64_t currentTick) {
    (void)coreId; (void)currentTick;
    // TODO: implement body here

}


// ============================================================
// TODO (Role 2): Implement createRandomProcess()
// Factory function used by Scheduler::batchLoop() and
// main.cpp's 'screen -s' handler to create new processes.
//
// Suggested implementation outline:
//   auto proc = std::make_shared<Process>(pid, name);
//
//   std::mt19937 rng(std::random_device{}() + pid);
//   std::uniform_int_distribution<uint32_t> insDist(minIns, maxIns);
//   uint32_t totalIns = insDist(rng);
//
//   std::uniform_int_distribution<int> typeDist(1, 10);
//   for (uint32_t i = 0; i < totalIns; i++) {
//       int r = typeDist(rng);
//       if      (r <= 6) proc->commands.push_back(make_shared<PrintCommand>("Hello from " + name + "!"));
//       else if (r == 7) proc->commands.push_back(make_shared<DeclareCommand>("x", 10));
//       else if (r == 8) proc->commands.push_back(make_shared<AddCommand>("x","x","",true,false,0,5));
//       else if (r == 9) proc->commands.push_back(make_shared<SubtractCommand>("x","x","",true,false,0,2));
//       else             proc->commands.push_back(make_shared<SleepCommand>(1));
//   }
//   return proc;
//
// NOTE: You can add ForCommands wrapping some of the above
//       instructions if you want to satisfy rubric FOR coverage.
// ============================================================
std::shared_ptr<Process> Process::createRandomProcess(int pid,
                                                      const std::string& name,
                                                      uint32_t minIns,
                                                      uint32_t maxIns) {
    (void)pid; (void)name; (void)minIns; (void)maxIns;
    // TODO: implement body here

    return nullptr; // REMOVE THIS LINE after implementing
}
