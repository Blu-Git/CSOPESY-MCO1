#pragma once

#include <cstdint>
#include <memory>
#include <string>
#include <vector>

class Process; // forward-declared to avoid a circular include with
               // ProcessModel.h

class ICommand {
public:
  virtual ~ICommand() = default;

  virtual void execute(Process *proc, int coreId, uint64_t currentTick) = 0;
};

// PRINT(msg): logs "(timestamp) Core:N "msg"", with varName's value appended if
// set.
class PrintCommand : public ICommand {
public:
  PrintCommand(std::string prefix, std::string varName = "");

  void execute(Process *proc, int coreId, uint64_t currentTick) override;

private:
  std::string prefix;
  std::string varName;
};

// DECLARE(var, value)
class DeclareCommand : public ICommand {
public:
  DeclareCommand(std::string varName, uint16_t value);

  void execute(Process *proc, int coreId, uint64_t currentTick) override;

private:
  std::string varName;
  uint16_t value;
};

// ADD(dest, op1, op2): each operand is a variable or a literal; result capped
// at 65535.
class AddCommand : public ICommand {
public:
  AddCommand(std::string destVar, std::string op1, std::string op2,
             bool op1IsVar, bool op2IsVar, uint16_t val1 = 0,
             uint16_t val2 = 0);

  void execute(Process *proc, int coreId, uint64_t currentTick) override;

private:
  std::string destVar;
  std::string op1Var, op2Var;
  bool op1IsVar, op2IsVar;
  uint16_t val1, val2;
};

// SUBTRACT(dest, op1, op2): result floored at 0.
class SubtractCommand : public ICommand {
public:
  SubtractCommand(std::string destVar, std::string op1, std::string op2,
                  bool op1IsVar, bool op2IsVar, uint16_t val1 = 0,
                  uint16_t val2 = 0);

  void execute(Process *proc, int coreId, uint64_t currentTick) override;

private:
  std::string destVar;
  std::string op1Var, op2Var;
  bool op1IsVar, op2IsVar;
  uint16_t val1, val2;
};

// SLEEP(X): gives up the CPU for X ticks.
class SleepCommand : public ICommand {
public:
  explicit SleepCommand(uint8_t ticks);

  void execute(Process *proc, int coreId, uint64_t currentTick) override;

private:
  uint8_t ticks;
};

// FOR([body], repeats): nestable up to 3 levels; stops early if the process
// sleeps.
class ForCommand : public ICommand {
public:
  ForCommand(std::vector<std::shared_ptr<ICommand>> body, int repeats);

  void execute(Process *proc, int coreId, uint64_t currentTick) override;

private:
  std::vector<std::shared_ptr<ICommand>> body;
  int repeats;
};
