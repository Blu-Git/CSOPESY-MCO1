#include "Instruction.h"
#include "Console.h"
#include "ProcessModel.h" 
#include <cstdint>
#include <string>
#include <utility>
#include <vector>

// ============================================================
// Constructors
// ============================================================
PrintCommand::PrintCommand(std::string prefix, std::string varName)
    : prefix(std::move(prefix)), varName(std::move(varName)) {}

DeclareCommand::DeclareCommand(std::string varName, uint16_t value)
    : varName(std::move(varName)), value(value) {}

AddCommand::AddCommand(std::string destVar, std::string op1, std::string op2,
                       bool op1IsVar, bool op2IsVar, uint16_t val1, uint16_t val2)
    : destVar(std::move(destVar)), op1Var(std::move(op1)), op2Var(std::move(op2)),
      op1IsVar(op1IsVar), op2IsVar(op2IsVar), val1(val1), val2(val2) {}

SubtractCommand::SubtractCommand(std::string destVar, std::string op1, std::string op2,
                                 bool op1IsVar, bool op2IsVar, uint16_t val1, uint16_t val2)
    : destVar(std::move(destVar)), op1Var(std::move(op1)), op2Var(std::move(op2)),
      op1IsVar(op1IsVar), op2IsVar(op2IsVar), val1(val1), val2(val2) {}

SleepCommand::SleepCommand(uint8_t ticks)
    : ticks(ticks) {}

ForCommand::ForCommand(std::vector<std::shared_ptr<ICommand>> body, int repeats)
    : body(std::move(body)), repeats(repeats) {}

// ============================================================
// PrintCommand::execute
// Logs: (MM/DD/YYYY HH:MM:SSAM) Core:<coreId> "<prefix>[varValue]"
// ============================================================
void PrintCommand::execute(Process* proc, int coreId, uint64_t currentTick) {
    (void)currentTick;

    std::string msg = prefix;
    if (!varName.empty())
        msg += std::to_string(proc->getVariable(varName));

    std::string logEntry = "(" + Console::getTimestamp() + ") Core:" +
                           std::to_string(coreId) + " \"" + msg + "\"";
    proc->addLog(logEntry);
}

// ============================================================
// DeclareCommand::execute
// ============================================================
void DeclareCommand::execute(Process* proc, int coreId, uint64_t currentTick) {
    (void)coreId;
    (void)currentTick;

    proc->setVariable(varName, value); // setVariable clamps internally
}

// ============================================================
// AddCommand::execute
// destVar = op1 + op2  (uint32 sum so overflow clamps to 65535)
// ============================================================
void AddCommand::execute(Process* proc, int coreId, uint64_t currentTick) {
    (void)coreId;
    (void)currentTick;

    uint16_t a = op1IsVar ? proc->getVariable(op1Var) : val1;
    uint16_t b = op2IsVar ? proc->getVariable(op2Var) : val2;

    uint32_t sum = (uint32_t)a + (uint32_t)b;
    proc->setVariable(destVar, sum);
}

// ============================================================
// SubtractCommand::execute
// destVar = op1 - op2  (floors at 0)
// ============================================================
void SubtractCommand::execute(Process* proc, int coreId,
                              uint64_t currentTick) {
    (void)coreId;
    (void)currentTick;

    int32_t a = op1IsVar ? proc->getVariable(op1Var) : val1;
    int32_t b = op2IsVar ? proc->getVariable(op2Var) : val2;

    int32_t diff = a - b;
    if (diff < 0)
        diff = 0;
    proc->setVariable(destVar, (uint32_t)diff);
}

// ============================================================
// SleepCommand::execute
// sleep() sets state = WAITING; the scheduler's coreWorker sees
// that after execute() returns and frees the core.
// ============================================================
void SleepCommand::execute(Process* proc, int coreId, uint64_t currentTick) {
    (void)coreId;
    (void)currentTick;

    proc->sleep(ticks);
}

// ============================================================
// ForCommand::execute
// ============================================================
void ForCommand::execute(Process* proc, int coreId, uint64_t currentTick) {
    for (int i = 0; i < repeats; i++) {
        for (size_t j = 0; j < body.size(); j++) {
            body[j]->execute(proc, coreId, currentTick);
            if (proc->state == ProcessState::WAITING)
                return; // CPU relinquished
        }
    }
}