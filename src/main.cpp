#include "Console.h"
#include "Initializer.h"
#include "Instruction.h"
#include "MemoryManager.h"
#include "ProcessModel.h"
#include "ReportUtil.h"
#include "Scheduler.h"
#include <atomic>
#include <cctype>
#include <chrono>
#include <iostream>
#include <memory>
#include <sstream>
#include <stdexcept>
#include <string>
#include <thread>
#include <vector>

// Process memory for screen -s / screen -c: a power of 2 in [64, 65536].
static bool parseMemSize(const std::string &text, uint32_t &out) {
  if (text.empty() || text.size() > 5)
    return false;
  for (char c : text)
    if (!std::isdigit((unsigned char)c))
      return false;
  uint32_t value = (uint32_t)std::stoul(text);
  if (value < 64 || value > 65536 || !Initializer::isPowerOfTwo(value))
    return false;
  out = value;
  return true;
}

// e.g. 1280 to "0x500"
static std::string toHex(uint32_t address) {
  std::ostringstream ss;
  ss << "0x" << std::uppercase << std::hex << address;
  return ss.str();
}

// TODO (Martin): violationTime must be "HH:MM:SS" (triggerViolation stores the
// full timestamp), and set hasMemoryViolation last so it doesn't reads a
// half-written time.
static void printViolation(const std::shared_ptr<Process> &proc) {
  std::cout
      << "Process " << proc->name
      << " shut down due to memory access violation error that occurred at "
      << proc->violationTime << ". " << toHex(proc->violationAddress)
      << " invalid.\n";
}

// process-smi inside a screen: logs plus progress.
void displayProcessSmi(std::shared_ptr<Process> proc) {
  std::cout << "\nProcess name: " << proc->name << "\n";
  std::cout << "ID:           " << proc->pid << "\n";
  std::cout << "\nLogs:\n";
  std::vector<std::string> logs = proc->getLogs();
  for (int i = 0; i < (int)logs.size(); i++) {
    std::cout << logs[i] << "\n";
  }
  std::cout << "\n";

  if (proc->hasMemoryViolation) {
    printViolation(proc);
    std::cout << "\n";
  } else if (proc->isFinished()) {
    std::cout << "Finished!\n\n";
  } else {
    std::cout << "Current instruction line: " << proc->counter.load() << "\n";
    std::cout << "Lines of code:            " << proc->commands.size()
              << "\n\n";
  }
}

void runScreenSession(std::shared_ptr<Process> proc) {
  Console::clear();
  std::cout << "Process Name: " << proc->name << "\n";
  std::cout << "ID:           " << proc->pid << "\n\n";

  // While attached, show the latest PRINT output 4 times a second
  // (process-smi still shows every line).
  std::atomic<bool> attached{true};
  std::thread printer([&]() {
    size_t shown = proc->getLogs().size();
    while (attached) {
      std::vector<std::string> logs = proc->getLogs();
      if (logs.size() > shown) {
        shown = logs.size();
        std::cout << logs.back() << "\n" << std::flush;
      }
      std::this_thread::sleep_for(std::chrono::milliseconds(250));
    }
  });

  bool inputClosed = false;
  std::string cmd;
  while (true) {
    std::cout << "root:\\> ";
    if (!std::getline(std::cin, cmd)) {
      inputClosed = true;
      break;
    }

    if (cmd == "process-smi") {
      displayProcessSmi(proc);
    } else if (cmd == "exit") {
      break;
    } else if (cmd != "") {
      std::cout << "Unknown command: " << cmd << "\n";
    }
  }

  attached = false;
  printer.join();
  if (inputClosed)
    return;

  Console::clear();
  Console::printHeader();
}

int main() {
  Console::printHeader();

  Initializer initializer;
  std::unique_ptr<MemoryManager> memManager = nullptr;
  std::unique_ptr<Scheduler> scheduler = nullptr;

  std::string line;
  while (true) {
    std::cout << "root:\\> ";
    if (!std::getline(std::cin, line))
      break;

    // Remove spaces at the start and end (and the \r from Windows).
    size_t first = line.find_first_not_of(" \t\r\n");
    if (first == std::string::npos)
      continue;
    size_t last = line.find_last_not_of(" \t\r\n");
    std::string cmd = line.substr(first, last - first + 1);

    if (cmd == "exit") {
      break;
    }

    if (cmd == "initialize") {
      if (initializer.loadConfig("config.txt")) {
        // Stop the old scheduler before replacing the memory manager it uses.
        if (scheduler) {
          scheduler->stop();
          scheduler.reset();
        }

        SystemConfig cfg = initializer.getConfig();
        memManager =
            std::make_unique<MemoryManager>(cfg.maxOverallMem, cfg.memPerFrame);
        memManager->resetBackingStore();

        scheduler = std::make_unique<Scheduler>(cfg, memManager.get());
        scheduler->start();
      }
      continue;
    }

    // Nothing else works until 'initialize' has been run.
    if (!initializer.getIsInitialized() || !scheduler) {
      std::cout
          << "Error: System not initialized. Please run 'initialize' first.\n";
      continue;
    }

    if (cmd == "clear") {
      Console::clear();
      Console::printHeader();
    } else if (cmd == "screen -ls") {
      ReportUtil::printScreenLs(*scheduler);
    } else if (cmd.rfind("screen -s ", 0) == 0) {
      // screen -s <name> <memory size>
      std::istringstream iss(cmd.substr(10));
      std::string name, memStr, extra;
      iss >> name >> memStr >> extra;

      if (!extra.empty()) {
        std::cout << "invalid command\n";
        continue;
      }

      uint32_t memSize = 0;
      if (!parseMemSize(memStr, memSize)) {
        std::cout << "invalid memory allocation\n";
        continue;
      }

      if (scheduler->findProcess(name) != nullptr) {
        std::cout << "Process " << name << " already exists.\n";
        continue;
      }

      SystemConfig cfg = initializer.getConfig();
      std::shared_ptr<Process> proc = Process::createRandomProcess(
          scheduler->nextPid(), name, cfg.minIns, cfg.maxIns, memSize);
      if (proc == nullptr) {
        std::cout << "Error: could not create process " << name << ".\n";
        continue;
      }

      memManager->allocateProcess(proc->pid, memSize);
      scheduler->addProcess(proc);
      runScreenSession(proc);
    } else if (cmd.rfind("screen -c ", 0) == 0) {
      // screen -c <name> <memory size> "<instructions>"
      std::string rest = cmd.substr(10);
      size_t openQuote = rest.find('"');
      size_t closeQuote = rest.rfind('"');
      if (openQuote == std::string::npos || closeQuote == openQuote ||
          rest.find_first_not_of(" \t", closeQuote + 1) != std::string::npos) {
        std::cout << "invalid command\n";
        continue;
      }

      std::istringstream iss(rest.substr(0, openQuote));
      std::string name, memStr, extra;
      iss >> name >> memStr >> extra;
      if (name.empty() || !extra.empty()) {
        std::cout << "invalid command\n";
        continue;
      }

      uint32_t memSize = 0;
      if (!parseMemSize(memStr, memSize)) {
        std::cout << "invalid memory allocation\n";
        continue;
      }

      // NOTE: The spec writes quotes inside the script as \" so turn them back
      // into "
      std::string script =
          rest.substr(openQuote + 1, closeQuote - openQuote - 1);
      size_t pos = 0;
      while ((pos = script.find("\\\"", pos)) != std::string::npos) {
        script.replace(pos, 2, "\"");
        pos++;
      }

      // NOTE: 1 - 50 semicolon-separated instructions
      size_t count = InstructionParser::tokenize(script).size();
      if (count < 1 || count > 50) {
        std::cout << "invalid command\n";
        continue;
      }

      // TODO (Martin): parseScript()
      std::vector<std::shared_ptr<ICommand>> commands;
      try {
        commands = InstructionParser::parseScript(script);
      } catch (const std::exception &) {
        commands.clear();
      }
      if (commands.empty()) {
        std::cout << "invalid command\n";
        continue;
      }

      if (scheduler->findProcess(name) != nullptr) {
        std::cout << "Process " << name << " already exists.\n";
        continue;
      }

      std::shared_ptr<Process> proc =
          std::make_shared<Process>(scheduler->nextPid(), name, memSize);
      proc->commands = commands;

      memManager->allocateProcess(proc->pid, memSize);
      scheduler->addProcess(proc);
      runScreenSession(proc);
    } else if (cmd.rfind("screen -r ", 0) == 0) {
      std::string name = cmd.substr(10);
      std::shared_ptr<Process> proc = scheduler->findProcess(name);

      if (proc == nullptr) {
        std::cout << "Process " << name << " not found.\n";
      } else if (proc->hasMemoryViolation) {
        printViolation(proc);
      } else if (proc->isFinished()) {
        std::cout << "Process " << name << " not found.\n";
      } else {
        runScreenSession(proc);
      }
    } else if (cmd == "process-smi") {
      // TODO (Trem): printProcessSmi() is still a placeholder.
      ReportUtil::printProcessSmi(*scheduler, *memManager);
    } else if (cmd == "vmstat") {
      // TODO (Trem): printVmstat() is still a placeholder.
      ReportUtil::printVmstat(*scheduler, *memManager);
    } else if (cmd == "scheduler-start") {
      scheduler->startBatch();
      std::cout << "Batch process generation started.\n";
    } else if (cmd == "scheduler-stop") {
      scheduler->stopBatch();
      std::cout << "Batch process generation stopped.\n";
    } else if (cmd == "report-util") {
      ReportUtil::writeReportFile(*scheduler);
    } else {
      std::cout << "Unknown command: " << cmd << "\n";
    }
  }

  if (scheduler)
    scheduler->stop();
  return 0;
}
