#include "Console.h"
#include "Initializer.h"
#include "CommandInterpreter.h"
#include "Scheduler.h"
#include "ReportUtil.h"
#include "ProcessModel.h"
#include <iostream>
#include <string>
#include <memory>
#include <sstream>

// ============================================================
// main.cpp  —  Role 1
// ============================================================
// Application entry point. Owns the main command loop and the
// screen session loop. Manages the lifecycle of the Initializer
// and Scheduler.
//
// Command structure (from rubric):
//   Before 'initialize' runs:
//     Only 'initialize', 'clear', and 'exit' are recognized.
//     All other commands print: "Error: System not initialized."
//
//   After 'initialize' runs:
//     initialize       → Re-initializes (reloads config, restarts scheduler)
//     clear            → Clears screen and reprints header
//     exit             → Stops scheduler, exits program
//     screen -s <name> → Creates new process, enters screen session
//     screen -r <name> → Re-attaches to existing process screen
//     screen -ls       → Calls ReportUtil::printScreenLs()
//     scheduler-start  → Calls scheduler->startBatch()
//     scheduler-stop   → Calls scheduler->stopBatch()
//     report-util      → Calls ReportUtil::writeReportFile()
//
// Prompt format: "root:\\> "
// ============================================================


// ============================================================
// runScreenSession(proc)
// Enters the per-process screen CLI session. Runs until the
// user types 'exit', which returns to the main menu.
//
// TODO (Role 1): Implement this function
//   1. Call Console::clear(), then print the attached screen header:
//        std::cout << "Process Name: " << proc->name << "\n";
//        std::cout << "ID:           " << proc->pid << "\n\n";
//
//   2. Enter a read loop prompting "root:\\> ":
//        std::string cmd;
//        while (true) {
//            std::cout << "root:\\> ";
//            std::getline(std::cin, cmd);
//
//            if cmd == "process-smi":  → call displayProcessSmi(proc)
//            if cmd == "exit":         → break out of loop, return to main menu
//            else print: "Unknown command: <cmd>"
//        }
//
//   3. After break, restore main menu:
//        Console::clear();
//        Console::printHeader();
//
// @param proc  Shared pointer to the process being viewed
// ============================================================

// Helper: Displays 'process-smi' output for a process screen.
// PRE-IMPLEMENTED — called by runScreenSession().
// Shows process info, all print logs, and current/total instruction count.
static void displayProcessSmi(const std::shared_ptr<Process>& proc) {
    std::cout << "\nProcess name: " << proc->name << "\n";
    std::cout << "ID:           " << proc->pid << "\n";
    std::cout << "\nLogs:\n";
    for (const auto& log : proc->logs) {
        std::cout << log << "\n";
    }
    std::cout << "\n";

    if (proc->isFinished()) {
        std::cout << "Finished!\n\n";
    } else {
        std::cout << "Current instruction line: " << proc->counter.load() << "\n";
        std::cout << "Lines of code:            " << proc->commands.size() << "\n\n";
    }
}

void runScreenSession(std::shared_ptr<Process> proc) {
    // TODO (Role 1): Implement the per-process screen CLI.
    // See function comment above for steps.
    // Use displayProcessSmi(proc) when user types "process-smi".
}


// ============================================================
// main()
// Entry point. Sets up the console, runs the main command loop.
//
// TODO (Role 1): Implement the main loop
//
// Skeleton:
//   Console::printHeader();
//
//   Initializer initializer;
//   std::unique_ptr<Scheduler> scheduler = nullptr;
//   int screenProcessIdCounter = 1000; // IDs for user-created (screen -s) processes
//
//   std::string line;
//   while (true) {
//       std::cout << "root:\\> ";
//       if (!std::getline(std::cin, line)) break; // Handle EOF (Ctrl+D / Ctrl+Z)
//
//       // TODO: Trim leading/trailing whitespace from 'line'
//       //   size_t first = line.find_first_not_of(" \t\r\n");
//       //   if (first == std::string::npos) continue;
//       //   size_t last  = line.find_last_not_of(" \t\r\n");
//       //   std::string cmd = line.substr(first, last - first + 1);
//
//       // TODO: Handle 'exit'
//       //   if (cmd == "exit") { if (scheduler) scheduler->stop(); break; }
//
//       // TODO: Handle 'clear'
//       //   if (cmd == "clear") { Console::clear(); Console::printHeader(); continue; }
//
//       // TODO: Handle 'initialize'
//       //   if (cmd == "initialize") {
//       //       if (initializer.loadConfig("config.txt")) {
//       //           if (scheduler) scheduler->stop();
//       //           scheduler = std::make_unique<Scheduler>(initializer.getConfig());
//       //           scheduler->start();
//       //       }
//       //       continue;
//       //   }
//
//       // TODO: Gatekeeper — block all other commands if not initialized
//       //   if (!initializer.getIsInitialized() || !scheduler) {
//       //       std::cout << "Error: System not initialized. Please run 'initialize' first.\n";
//       //       continue;
//       //   }
//
//       // TODO: Handle 'screen -ls'
//       //   ReportUtil::printScreenLs(*scheduler);
//
//       // TODO: Handle 'screen -s <name>'
//       //   Extract name from: cmd.substr(10)
//       //   Create process: Process::createRandomProcess(++screenProcessIdCounter, name, ...)
//       //   Add to scheduler: scheduler->addProcess(proc)
//       //   Enter screen:     runScreenSession(proc)
//
//       // TODO: Handle 'screen -r <name>'
//       //   Extract name from: cmd.substr(10)
//       //   Find:  auto proc = scheduler->findProcess(name)
//       //   If not found or finished: print "Process <name> not found."
//       //   Else:  runScreenSession(proc)
//
//       // TODO: Handle 'scheduler-start'
//       //   scheduler->startBatch();
//       //   std::cout << "Batch process generation started.\n";
//
//       // TODO: Handle 'scheduler-stop'
//       //   scheduler->stopBatch();
//       //   std::cout << "Batch process generation stopped.\n";
//
//       // TODO: Handle 'report-util'
//       //   ReportUtil::writeReportFile(*scheduler);
//
//       // TODO: Handle unrecognized commands
//       //   std::cout << "Unknown command: " << cmd << "\n";
//   }
//
//   return 0;
// ============================================================
int main() {

    Console::printHeader();

    Initializer initializer;
    std::unique_ptr<Scheduler> scheduler = nullptr;
    int screenProcessIdCounter = 1000;

    std::string line;
    while (true) {
        std::cout << "root:\\> ";
        if (!std::getline(std::cin, line)) break;

        // TODO: Trim whitespace and implement the full command dispatch above.
        // Remove this placeholder when done:
        if (line == "exit") break;
    }

    if (scheduler) scheduler->stop();
    return 0;
}
