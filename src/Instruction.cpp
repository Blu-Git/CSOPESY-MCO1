#include "Instruction.h"
#include "ProcessModel.h"   // Needed for Process class and ProcessState enum
#include "Console.h"        // Needed for Console::getTimestamp()
#include <sstream>

// ============================================================
// Instruction.cpp  —  Role 2
// ============================================================
// Implements each instruction's execute() method.
// The constructors are pre-implemented — only execute() bodies
// need to be filled in.
//
// DEPENDENCY NOTE:
//   ProcessModel.h is included HERE (not in Instruction.h) to
//   avoid a circular include cycle:
//     Instruction.h → ProcessModel.h → Instruction.h
//   Forward-declaring Process in Instruction.h breaks the cycle.
// ============================================================


// ============================================================
// PrintCommand
// ============================================================

// PRE-IMPLEMENTED: Constructor
PrintCommand::PrintCommand(std::string prefix, std::string varName)
    : prefix(std::move(prefix)), varName(std::move(varName)) {}

// TODO (Role 2): Implement execute()
// Goal: Append a formatted log entry to proc->logs.
//
// Log format: "(MM/DD/YYYY HH:MM:SSAM) Core:<coreId> \"<message>\""
//
// Steps:
//   1. Start with msg = prefix.
//   2. If varName is not empty, append the value of proc->getVariable(varName)
//      as a decimal string: msg += std::to_string(proc->getVariable(varName));
//   3. Get the current timestamp: std::string ts = Console::getTimestamp();
//   4. Build the log string using std::ostringstream:
//        oss << "(" << ts << ") Core:" << coreId << " \"" << msg << "\"";
//   5. Call proc->addLog(oss.str());
void PrintCommand::execute(Process* proc, int coreId, uint64_t currentTick) {
    (void)currentTick; // unused — suppress compiler warning

    // TODO: implement body here

}


// ============================================================
// DeclareCommand
// ============================================================

// PRE-IMPLEMENTED: Constructor
DeclareCommand::DeclareCommand(std::string varName, uint16_t value)
    : varName(std::move(varName)), value(value) {}

// TODO (Role 2): Implement execute()
// Goal: Store 'value' into the process memory table under 'varName'.
//
// Steps:
//   1. Call proc->setVariable(varName, value);
//      setVariable() handles clamping to [0, 65535] internally.
void DeclareCommand::execute(Process* proc, int coreId, uint64_t currentTick) {
    (void)coreId;
    (void)currentTick;

    // TODO: implement body here

}


// ============================================================
// AddCommand
// ============================================================

// PRE-IMPLEMENTED: Constructor
AddCommand::AddCommand(std::string destVar,
                       std::string op1, std::string op2,
                       bool op1IsVar, bool op2IsVar,
                       uint16_t val1, uint16_t val2)
    : destVar(std::move(destVar)),
      op1Var(std::move(op1)), op2Var(std::move(op2)),
      op1IsVar(op1IsVar), op2IsVar(op2IsVar),
      val1(val1), val2(val2) {}

// TODO (Role 2): Implement execute()
// Goal: Compute destVar = op1 + op2 and store (clamped to [0,65535]).
//
// Steps:
//   1. uint32_t a = op1IsVar ? proc->getVariable(op1Var) : val1;
//   2. uint32_t b = op2IsVar ? proc->getVariable(op2Var) : val2;
//   3. uint32_t sum = a + b;
//   4. proc->setVariable(destVar, sum);  // clamps automatically
void AddCommand::execute(Process* proc, int coreId, uint64_t currentTick) {
    (void)coreId;
    (void)currentTick;

    // TODO: implement body here

}


// ============================================================
// SubtractCommand
// ============================================================

// PRE-IMPLEMENTED: Constructor
SubtractCommand::SubtractCommand(std::string destVar,
                                 std::string op1, std::string op2,
                                 bool op1IsVar, bool op2IsVar,
                                 uint16_t val1, uint16_t val2)
    : destVar(std::move(destVar)),
      op1Var(std::move(op1)), op2Var(std::move(op2)),
      op1IsVar(op1IsVar), op2IsVar(op2IsVar),
      val1(val1), val2(val2) {}

// TODO (Role 2): Implement execute()
// Goal: Compute destVar = op1 - op2, clamped at 0 (no negatives).
//
// Steps:
//   1. int32_t a = op1IsVar ? proc->getVariable(op1Var) : val1;
//   2. int32_t b = op2IsVar ? proc->getVariable(op2Var) : val2;
//   3. int32_t diff = a - b;
//   4. if (diff < 0) diff = 0;
//   5. proc->setVariable(destVar, (uint32_t)diff);
void SubtractCommand::execute(Process* proc, int coreId, uint64_t currentTick) {
    (void)coreId;
    (void)currentTick;

    // TODO: implement body here

}


// ============================================================
// SleepCommand
// ============================================================

// PRE-IMPLEMENTED: Constructor
SleepCommand::SleepCommand(uint8_t ticks) : ticks(ticks) {}

// TODO (Role 2): Implement execute()
// Goal: Put the process to sleep and signal the CPU to relinquish it.
//
// Steps:
//   1. Call proc->sleep(ticks);
//      sleep() sets proc->state = ProcessState::WAITING
//              and proc->sleepTicksRemaining = ticks.
//   The coreWorker in Scheduler.cpp checks for WAITING state
//   after each execute() call and handles the queue movement.
void SleepCommand::execute(Process* proc, int coreId, uint64_t currentTick) {
    (void)coreId;
    (void)currentTick;

    // TODO: implement body here

}


// ============================================================
// ForCommand
// ============================================================

// PRE-IMPLEMENTED: Constructor
ForCommand::ForCommand(std::vector<std::shared_ptr<ICommand>> body, int repeats)
    : body(std::move(body)), repeats(repeats) {}

// TODO (Role 2): Implement execute()
// Goal: Execute the body instructions 'repeats' times.
//       Exit the loop early if the process enters WAITING state.
//
// Steps:
//   for (int i = 0; i < repeats; i++) {
//       for (const auto& cmd : body) {
//           cmd->execute(proc, coreId, currentTick);
//           if (proc->state == ProcessState::WAITING) return;
//       }
//   }
//
// NOTE: ForCommand can be nested up to 3 levels deep.
//       Each nesting level just means a ForCommand body
//       contains another ForCommand — no special handling needed
//       beyond the above loop structure.
void ForCommand::execute(Process* proc, int coreId, uint64_t currentTick) {
    (void)proc; (void)coreId; (void)currentTick;
    // TODO: implement body here

}
