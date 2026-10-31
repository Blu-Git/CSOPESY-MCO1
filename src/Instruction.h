#pragma once

#include <string>
#include <vector>
#include <memory>
#include <cstdint>

// ============================================================
// Instruction.h  —  Role 2
// ============================================================
// Defines the ICommand interface and all concrete VM instruction
// classes. Each instruction is created at process generation time
// and stored in Process::commands. At runtime, executeNext()
// calls execute() on the current instruction.
//
// Instruction types from rubric:
//   PRINT    (msg)              — logs a timestamped message
//   DECLARE  (var, value)       — declares a uint16_t variable
//   ADD      (v1, v2, v3)       — v1 = v2 + v3  (clamped)
//   SUBTRACT (v1, v2, v3)       — v1 = v2 - v3  (clamped, floor 0)
//   SLEEP    (X)                — relinquishes CPU for X ticks
//   FOR      ([insts], repeats) — loops body up to 3 levels deep
//
// Forward-declaring Process so Instruction.h doesn't need to
// include ProcessModel.h (prevents circular dependency).
// ============================================================

class Process; // Forward declaration

// ============================================================
// ICommand  —  Abstract base for all VM instructions
// ============================================================
class ICommand {
public:
    virtual ~ICommand() = default;

    // --------------------------------------------------------
    // execute(proc, coreId, currentTick)
    // Executes this instruction on the given process.
    // @param proc        Pointer to the owning Process (for
    //                    memory access via getVariable/setVariable
    //                    and logging via addLog)
    // @param coreId      Index of the CPU core running this process
    //                    (used for log output in PrintCommand)
    // @param currentTick Global CPU cycle counter at execution time
    //                    (available if needed; can be ignored)
    // --------------------------------------------------------
    virtual void execute(Process* proc, int coreId, uint64_t currentTick) = 0;
};

// ============================================================
// PrintCommand  —  PRINT (msg)  or  PRINT (msg + varName)
// ============================================================
// Logs a message to proc->logs in the format:
//   "(MM/DD/YYYY HH:MM:SSAM) Core:<coreId> "<msg>[varValue]""
//
// If varName is non-empty, append the variable's current value
// (as a decimal number) to the prefix string.
// ============================================================
class PrintCommand : public ICommand {
public:
    // @param prefix   The literal text to print
    // @param varName  Optional variable name whose value is appended
    //                 (empty string = no variable)
    PrintCommand(std::string prefix, std::string varName = "");

    // TODO (Role 2): Implement execute() in Instruction.cpp
    //   1. Build msg = prefix.
    //   2. If varName is not empty, append proc->getVariable(varName) as a string.
    //   3. Get a timestamp via Console::getTimestamp().
    //   4. Format the log entry as:
    //        "(timestamp) Core:<coreId> \"<msg>\""
    //   5. Call proc->addLog(logEntry).
    void execute(Process* proc, int coreId, uint64_t currentTick) override;

private:
    std::string prefix;
    std::string varName;
};

// ============================================================
// DeclareCommand  —  DECLARE (var, value)
// ============================================================
// Declares a uint16_t variable in the process memory table.
// If the variable already exists, it overwrites the value.
// Value is clamped to [0, 65535] via proc->setVariable().
// ============================================================
class DeclareCommand : public ICommand {
public:
    // @param varName  Name of the variable to declare
    // @param value    Initial value (uint16_t, already in range)
    DeclareCommand(std::string varName, uint16_t value);

    // TODO (Role 2): Implement execute() in Instruction.cpp
    //   1. Call proc->setVariable(varName, value).
    //      (setVariable handles clamping internally)
    void execute(Process* proc, int coreId, uint64_t currentTick) override;

private:
    std::string varName;
    uint16_t value;
};

// ============================================================
// AddCommand  —  ADD (destVar, op2, op3)
// ============================================================
// Computes: destVar = op2 + op3
// Each operand can be either a named variable or a literal value.
// Result is clamped to [0, 65535] via proc->setVariable().
// Variables are auto-declared to 0 if not previously declared
// (this is handled by proc->getVariable() returning 0 for unknowns).
// ============================================================
class AddCommand : public ICommand {
public:
    // @param destVar   Variable name to store the result
    // @param op1       Name of operand 1 (used if op1IsVar = true)
    // @param op2       Name of operand 2 (used if op2IsVar = true)
    // @param op1IsVar  True if operand 1 is a variable, false if it's a literal
    // @param op2IsVar  True if operand 2 is a variable, false if it's a literal
    // @param val1      Literal value for operand 1 (used if op1IsVar = false)
    // @param val2      Literal value for operand 2 (used if op2IsVar = false)
    AddCommand(std::string destVar,
               std::string op1, std::string op2,
               bool op1IsVar, bool op2IsVar,
               uint16_t val1 = 0, uint16_t val2 = 0);

    // TODO (Role 2): Implement execute() in Instruction.cpp
    //   1. Resolve operand a: if op1IsVar, a = proc->getVariable(op1Var), else a = val1.
    //   2. Resolve operand b: if op2IsVar, b = proc->getVariable(op2Var), else b = val2.
    //   3. Compute sum = (uint32_t)a + (uint32_t)b.  (use uint32 to detect overflow)
    //   4. Call proc->setVariable(destVar, sum).     (setVariable clamps to [0,65535])
    void execute(Process* proc, int coreId, uint64_t currentTick) override;

private:
    std::string destVar;
    std::string op1Var, op2Var;
    bool op1IsVar, op2IsVar;
    uint16_t val1, val2;
};

// ============================================================
// SubtractCommand  —  SUBTRACT (destVar, op2, op3)
// ============================================================
// Computes: destVar = op2 - op3
// Result is clamped at 0 (floor) — no negative uint16 values.
// ============================================================
class SubtractCommand : public ICommand {
public:
    // @param destVar   Variable name to store the result
    // @param op1       Name of operand 1 (used if op1IsVar = true)
    // @param op2       Name of operand 2 (used if op2IsVar = true)
    // @param op1IsVar  True if operand 1 is a variable
    // @param op2IsVar  True if operand 2 is a variable
    // @param val1      Literal value for operand 1 (if op1IsVar = false)
    // @param val2      Literal value for operand 2 (if op2IsVar = false)
    SubtractCommand(std::string destVar,
                    std::string op1, std::string op2,
                    bool op1IsVar, bool op2IsVar,
                    uint16_t val1 = 0, uint16_t val2 = 0);

    // TODO (Role 2): Implement execute() in Instruction.cpp
    //   1. Resolve operand a (int32_t) same as AddCommand.
    //   2. Resolve operand b (int32_t).
    //   3. diff = a - b. If diff < 0, clamp to 0.
    //   4. Call proc->setVariable(destVar, (uint32_t)diff).
    void execute(Process* proc, int coreId, uint64_t currentTick) override;

private:
    std::string destVar;
    std::string op1Var, op2Var;
    bool op1IsVar, op2IsVar;
    uint16_t val1, val2;
};

// ============================================================
// SleepCommand  —  SLEEP (X)
// ============================================================
// Puts the process to sleep for X CPU ticks.
// The process IMMEDIATELY relinquishes the CPU core when this
// instruction executes. The scheduler moves it to the waiting
// queue and wakes it after X scheduler ticks.
// ============================================================
class SleepCommand : public ICommand {
public:
    // @param ticks  Number of CPU ticks to sleep (uint8_t, 0–255)
    explicit SleepCommand(uint8_t ticks);

    // TODO (Role 2): Implement execute() in Instruction.cpp
    //   1. Call proc->sleep(ticks).
    //      (sleep() sets state = WAITING and sleepTicksRemaining = ticks)
    //   The scheduler's coreWorker checks for WAITING state after execute()
    //   and moves the process to the waiting queue automatically.
    void execute(Process* proc, int coreId, uint64_t currentTick) override;

private:
    uint8_t ticks;
};

// ============================================================
// ForCommand  —  FOR ([instructions], repeats)
// ============================================================
// Executes a list of instructions 'repeats' times in a loop.
// Supports nesting up to 3 levels deep (a ForCommand's body
// can contain other ForCommands, up to 3 total levels).
//
// IMPORTANT: If any instruction inside the body puts the
// process into WAITING state (via SleepCommand), the loop
// must exit early — call return immediately.
// ============================================================
class ForCommand : public ICommand {
public:
    // @param body     The list of instructions to repeat
    // @param repeats  Number of times to loop the body
    ForCommand(std::vector<std::shared_ptr<ICommand>> body, int repeats);

    // TODO (Role 2): Implement execute() in Instruction.cpp
    //   for (int i = 0; i < repeats; i++) {
    //       for each cmd in body:
    //           cmd->execute(proc, coreId, currentTick);
    //           if (proc->state == ProcessState::WAITING) return; // CPU relinquished
    //   }
    //
    // NOTE: You need to include ProcessModel.h in Instruction.cpp
    //       (NOT in Instruction.h — avoids circular dependency)
    //       to access ProcessState::WAITING via proc->state.
    void execute(Process* proc, int coreId, uint64_t currentTick) override;

private:
    std::vector<std::shared_ptr<ICommand>> body;
    int repeats;
};
