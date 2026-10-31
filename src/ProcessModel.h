#pragma once

#include "Instruction.h"
#include <string>
#include <vector>
#include <unordered_map>
#include <memory>
#include <atomic>
#include <cstdint>

// ============================================================
// ProcessModel.h  —  Role 2
// ============================================================
// Defines the Process Control Block (PCB) — the data structure
// that represents one running process in the emulator.
//
// Each Process has:
//   - Identity:   pid, name, createdAt timestamp
//   - Scheduling: state, coreId, sleepTicksRemaining, quantumUsed
//   - VM State:   counter (program counter), commands[], memory{}
//   - Logging:    logs[] (for process-smi display)
//
// NOTE: This file is named ProcessModel.h (NOT Process.h) to
//       avoid shadowing the Windows CRT <process.h> header that
//       gets pulled in transitively through <thread>/<mutex> on
//       MinGW. Do NOT rename it.
// ============================================================

enum class ProcessState {
    READY,    // Waiting in the ready queue to be assigned a core
    RUNNING,  // Assigned to a core and actively executing
    WAITING,  // Sleeping (SLEEP instruction) — waiting for ticks to expire
    FINISHED  // All instructions have been executed
};

class Process {
public:
    // ---- Identity ----
    int         pid;        // Unique process ID
    std::string name;       // Process name (e.g. "p01", or user-given name)
    std::string createdAt;  // Timestamp from Console::getTimestamp() at creation

    // ---- Scheduling State ----
    int          coreId              = -1;              // Core index currently executing this process (-1 = unassigned)
    ProcessState state               = ProcessState::READY;
    int          sleepTicksRemaining = 0;               // Countdown for SLEEP instruction
    int          quantumUsed         = 0;               // Instructions executed in current RR quantum

    // ---- VM State ----
    std::atomic<int>                              counter{0};  // Program counter (index into commands[])
    std::vector<std::shared_ptr<ICommand>>        commands;    // All instructions for this process
    std::unordered_map<std::string, uint16_t>     memory;      // Variable symbol table (uint16_t clamped)

    // ---- Logs (for process-smi) ----
    std::vector<std::string> logs; // Each entry is a formatted log line from PrintCommand

    // --------------------------------------------------------
    // Constructor
    // @param pid   Unique process ID (assigned by Scheduler)
    // @param name  Human-readable process name
    // Sets createdAt via Console::getTimestamp()
    // --------------------------------------------------------
    Process(int pid, std::string name);

    // --------------------------------------------------------
    // getVariable(varName)  [PRE-IMPLEMENTED]
    // Looks up a variable in the memory table.
    // If the variable does not exist, it is auto-declared to 0
    // (as required by the rubric for ADD/SUBTRACT operands).
    // @param  varName  Variable name to look up
    // @return uint16_t value (0 if not previously declared)
    // --------------------------------------------------------
    uint16_t getVariable(const std::string& varName);

    // --------------------------------------------------------
    // setVariable(varName, value)  [PRE-IMPLEMENTED]
    // Sets a variable in the memory table, clamping to [0, 65535].
    // If value > 65535, it is stored as 65535.
    // @param varName  Variable name
    // @param value    New value (uint32_t to safely accept overflow sums)
    // --------------------------------------------------------
    void setVariable(const std::string& varName, uint32_t value);

    // --------------------------------------------------------
    // addLog(logLine)  [PRE-IMPLEMENTED]
    // Appends a formatted string to the logs vector.
    // Called by PrintCommand::execute().
    // @param logLine  Fully-formatted log string to append
    // --------------------------------------------------------
    void addLog(const std::string& logLine);

    // --------------------------------------------------------
    // sleep(ticks)  [PRE-IMPLEMENTED]
    // Sets the process state to WAITING and sets the sleep
    // countdown. Called by SleepCommand::execute().
    // The Scheduler's schedulerLoop decrements sleepTicksRemaining
    // each cycle and moves the process back to READY when done.
    // @param ticks  Number of CPU ticks to sleep (uint8_t)
    // --------------------------------------------------------
    void sleep(uint8_t ticks);

    // --------------------------------------------------------
    // isFinished()  [PRE-IMPLEMENTED]
    // Returns true when the program counter has reached the
    // end of the commands vector.
    // @return bool — true if all instructions executed
    // --------------------------------------------------------
    bool isFinished() const;

    // --------------------------------------------------------
    // executeNext(coreId, currentTick)
    // Executes the next instruction pointed to by counter,
    // then increments counter. If the process is already
    // finished, sets state to FINISHED.
    //
    // TODO (Role 2): Implement in ProcessModel.cpp
    //   1. Check if counter < commands.size().
    //   2. Call commands[counter]->execute(this, coreId, currentTick).
    //   3. Increment counter (counter++).
    //   4. If counter >= commands.size(), set state = ProcessState::FINISHED.
    //   Else (counter already >= size): set state = ProcessState::FINISHED.
    //
    // NOTE: counter is std::atomic<int>. Load it into a local int first:
    //       int pc = counter.load();
    //       Then check, execute, and counter.fetch_add(1).
    //
    // @param coreId      Core index executing this instruction (passed to execute())
    // @param currentTick Global CPU tick count (passed to execute())
    // --------------------------------------------------------
    void executeNext(int coreId, uint64_t currentTick);

    // --------------------------------------------------------
    // createRandomProcess(pid, name, minIns, maxIns)  [STATIC FACTORY]
    // Creates a new Process with a randomly generated instruction list.
    // Instruction count is uniformly random in [minIns, maxIns].
    //
    // TODO (Role 2): Implement in ProcessModel.cpp
    //   1. Create proc = std::make_shared<Process>(pid, name).
    //   2. Use std::mt19937 rng(std::random_device{}()) seeded with pid.
    //   3. Use std::uniform_int_distribution to choose totalIns in [minIns, maxIns].
    //   4. For each instruction, randomly choose a type (use a distribution):
    //        ~60% PRINT:     PrintCommand("Hello from " + name + "!")
    //        ~15% DECLARE:   DeclareCommand("x", randomVal)
    //        ~10% ADD:       AddCommand("x", "x", "", true, false, 0, randomSmallVal)
    //        ~10% SUBTRACT:  SubtractCommand("x", "x", "", true, false, 0, randomSmallVal)
    //        ~5%  SLEEP:     SleepCommand(randomTicks 1–5)
    //      You may also insert occasional ForCommands with small bodies.
    //   5. Push each instruction to proc->commands.
    //   6. Return proc.
    //
    // @param pid     Process ID for the new process
    // @param name    Name for the new process
    // @param minIns  Minimum number of instructions to generate
    // @param maxIns  Maximum number of instructions to generate
    // @return shared_ptr<Process> with randomized instruction list
    // --------------------------------------------------------
    static std::shared_ptr<Process> createRandomProcess(int pid,
                                                        const std::string& name,
                                                        uint32_t minIns,
                                                        uint32_t maxIns);
};
