#include "Console.h"
#include "Initializer.h"
#include "MemoryManager.h"
#include "ProcessModel.h"
#include "ReportUtil.h"
#include "Scheduler.h"
#include <iostream>
#include <memory>
#include <sstream>
#include <string>
#include <vector>

/**
 * @file main.cpp
 * @brief Main Menu console, CLI command interpreter, and screen multiplexer.
 * @author Role 1
 */

/**
 * @brief Displays detailed process information when 'process-smi' is invoked
 * INSIDE an active screen session (MCO1 functionality).
 * @param proc Pointer to the active process.
 */
void displayProcessSmi(std::shared_ptr<Process> proc) {
  std::cout << "\nProcess name: " << proc->name << "\n";
  std::cout << "ID:           " << proc->pid << "\n";
  std::cout << "\nLogs:\n";
  std::vector<std::string> logs = proc->getLogs();
  for (int i = 0; i < static_cast<int>(logs.size()); i++) {
    std::cout << logs[i] << "\n";
  }
  std::cout << "\n";

  if (proc->hasMemoryViolation) {
    std::cout << "SHUT DOWN due to memory access violation at " << proc->violationTime
              << " (0x" << std::hex << proc->violationAddress << std::dec << " invalid)!\n\n";
  } else if (proc->isFinished()) {
    std::cout << "Finished!\n\n";
  } else {
    std::cout << "Current instruction line: " << proc->counter.load() << "\n";
    std::cout << "Lines of code:            " << proc->commands.size() << "\n\n";
  }
}

/**
 * @brief Opens and manages an interactive multiplexed screen session for a process (MCO1).
 * Spawns a background worker thread to stream new logs in real time.
 * @param proc Pointer to the target process.
 */
void runScreenSession(std::shared_ptr<Process> proc) {
  Console::clear();
  std::cout << "Process Name: " << proc->name << "\n";
  std::cout << "ID:           " << proc->pid << "\n\n";

  std::string cmd;
  while (true) {
    std::cout << "root:\\> ";
    if (!std::getline(std::cin, cmd))
      return;

    if (cmd == "process-smi") {
      displayProcessSmi(proc);
    } else if (cmd == "exit") {
      break;
    } else if (cmd != "") {
      std::cout << "Unknown command: " << cmd << "\n";
    }
  }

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

    // Trim leading/trailing whitespace
    size_t first = line.find_first_not_of(" \t\r\n");
    if (first == std::string::npos)
      continue;
    size_t last = line.find_last_not_of(" \t\r\n");
    std::string cmd = line.substr(first, last - first + 1);

    if (cmd == "exit") {
      break;
    }

    // =========================================================================
    // INITIALIZE GATEKEEPER (MCO1)
    // =========================================================================
    if (cmd == "initialize") {
      if (initializer.loadConfig("config.txt")) {
        if (scheduler)
          scheduler->stop();

        SystemConfig cfg = initializer.getConfig();

        // Construct MO2 MemoryManager and Scheduler
        memManager = std::make_unique<MemoryManager>(cfg.maxOverallMem, cfg.memPerFrame);
        memManager->resetBackingStore();

        scheduler = std::make_unique<Scheduler>(cfg, memManager.get());
        scheduler->start();
      }
      continue;
    }

    if (!initializer.getIsInitialized() || !scheduler) {
      std::cout << "Error: System not initialized. Please run 'initialize' first.\n";
      continue;
    }

    // =========================================================================
    // MCO1 Commands
    // =========================================================================
    if (cmd == "clear") {
      Console::clear();
      Console::printHeader();
    } else if (cmd == "screen -ls") {
      ReportUtil::printScreenLs(*scheduler);
    }

    // =========================================================================
    // TODO [Role 1]: Update "screen -s <process_name> <process_memory_size>" (MO2)
    // =========================================================================
    // INSTRUCTIONS:
    // 1. Parse process_name and process_memory_size from tokens after "screen -s ".
    // 2. Validate memory size:
    //    - Must be a power of 2, and must be >= 64 bytes (Initializer::isPowerOfTwo).
    //    - If invalid or missing, output: "invalid memory allocation\n" and continue.
    // 3. Ensure process_name does not already exist in scheduler->findProcess(name).
    // 4. Create process: Process::createRandomProcess(pid, name, minIns, maxIns, memSize).
    // 5. Register with memory manager: memManager->allocateProcess(proc->pid, memSize).
    // 6. Add to scheduler: scheduler->addProcess(proc).
    // 7. Open interactive screen session: runScreenSession(proc).
    // =========================================================================
    else if (cmd.rfind("screen -s ", 0) == 0 && cmd.size() > 10) {
      std::string args = cmd.substr(10);
      std::istringstream iss(args);
      std::string name;
      std::string memStr;
      iss >> name >> memStr;

      // TODO [Role 1]: Parse and validate memStr as power-of-2 >= 64
      uint32_t memSize = 64; // Fallback default
      if (!memStr.empty()) {
        try { memSize = static_cast<uint32_t>(std::stoul(memStr)); } catch (...) {}
      }

      if (scheduler->findProcess(name) != nullptr) {
        std::cout << "Process " << name << " already exists.\n";
        continue;
      }

      SystemConfig cfg = initializer.getConfig();
      std::shared_ptr<Process> proc = Process::createRandomProcess(
          scheduler->nextPid(), name, cfg.minIns, cfg.maxIns, memSize);
      if (!proc) {
        std::cout << "Error: could not create process " << name << ".\n";
        continue;
      }

      if (memManager) {
        memManager->allocateProcess(proc->pid, memSize);
      }
      scheduler->addProcess(proc);
      runScreenSession(proc);
    }

    // =========================================================================
    // TODO [Role 1]: Implement "screen -c <name> <mem_size> \"<instructions>\"" (MO2)
    // =========================================================================
    // INSTRUCTIONS:
    // 1. Parse name, mem_size, and quoted instruction string.
    // 2. Validate memory size (power of 2, >= 64); if invalid, print "invalid memory allocation\n".
    // 3. Parse script using InstructionParser::parseScript(rawScript).
    //    - If instruction count < 1 or > 50 or syntax invalid:
    //      catch exception and print "invalid command\n".
    // 4. Create process, assign parsed commands, allocate memory, add to scheduler,
    //    and enter screen session: runScreenSession(proc).
    // =========================================================================
    else if (cmd.rfind("screen -c ", 0) == 0 && cmd.size() > 10) {
      // Template stub for Role 1
      std::cout << "// TODO [Role 1]: Implement screen -c command parsing\n";
    }

    // =========================================================================
    // TODO [Role 1]: Update "screen -r <process_name>" with Violation Diagnostics (MO2)
    // =========================================================================
    // INSTRUCTIONS:
    // 1. Find process in scheduler: proc = scheduler->findProcess(name).
    // 2. If proc == nullptr, print: "Process <name> not found.\n".
    // 3. If proc->hasMemoryViolation is true:
    //    - Output exact rubric error message:
    //      "Process <name> shut down due to memory access violation error that occurred at <HH:MM:SS>. <Hex address> invalid.\n"
    //    - Do NOT enter screen session.
    // 4. If proc->isFinished(), print: "Process <name> has finished execution.\n".
    // 5. Otherwise, attach interactive session: runScreenSession(proc).
    // =========================================================================
    else if (cmd.rfind("screen -r ", 0) == 0 && cmd.size() > 10) {
      std::string name = cmd.substr(10);
      std::shared_ptr<Process> proc = scheduler->findProcess(name);

      if (!proc) {
        std::cout << "Process " << name << " not found.\n";
      } else if (proc->hasMemoryViolation) {
        // TODO [Role 1]: Format memory access violation error message
        std::cout << "Process " << name
                  << " shut down due to memory access violation error that occurred at "
                  << proc->violationTime << ". 0x"
                  << std::hex << proc->violationAddress << std::dec
                  << " invalid.\n";
      } else if (proc->isFinished()) {
        std::cout << "Process " << name << " has finished execution.\n";
      } else {
        runScreenSession(proc);
      }
    }

    // =========================================================================
    // MO2 Monitoring Commands (Main Menu)
    // =========================================================================
    else if (cmd == "process-smi") {
      if (memManager) {
        ReportUtil::printProcessSmi(*scheduler, *memManager);
      }
    } else if (cmd == "vmstat") {
      if (memManager) {
        ReportUtil::printVmstat(*scheduler, *memManager);
      }
    }

    // =========================================================================
    // Scheduler Batch Generation Commands (MCO1)
    // =========================================================================
    else if (cmd == "scheduler-start") {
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
