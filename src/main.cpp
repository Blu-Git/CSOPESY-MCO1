#include "Console.h"
#include "Initializer.h"
#include "ProcessModel.h"
#include "ReportUtil.h"
#include "Scheduler.h"
#include <atomic>
#include <chrono>
#include <iostream>
#include <memory>
#include <string>
#include <thread>
#include <vector>

void displayProcessSmi(std::shared_ptr<Process> proc) {
  std::cout << "\nProcess name: " << proc->name << "\n";
  std::cout << "ID:           " << proc->pid << "\n";
  std::cout << "\nLogs:\n";
  std::vector<std::string> logs = proc->getLogs();
  for (int i = 0; i < (int)logs.size(); i++) {
    std::cout << logs[i] << "\n";
  }
  std::cout << "\n";

  if (proc->isFinished()) {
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

  std::atomic<bool> attached{true};
  std::thread printer([&]() {
    size_t shown = proc->getLogs().size();
    while (attached) {
      std::vector<std::string> logs = proc->getLogs();
      for (; shown < logs.size(); shown++)
        std::cout << logs[shown] << "\n";
      std::cout.flush();
      std::this_thread::sleep_for(std::chrono::milliseconds(100));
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
        if (scheduler)
          scheduler->stop();
        scheduler = std::make_unique<Scheduler>(initializer.getConfig());
        scheduler->start();
      }
      continue;
    }

    // NOTE: Nothing else works here until 'initialize' has been run!!!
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
    } else if (cmd.substr(0, 10) == "screen -s " && cmd.size() > 10) {
      std::string name = cmd.substr(10);

      if (scheduler->findProcess(name) != nullptr) {
        std::cout << "Process " << name << " already exists.\n";
        continue;
      }

      SystemConfig cfg = initializer.getConfig();
      std::shared_ptr<Process> proc = Process::createRandomProcess(
          scheduler->nextPid(), name, cfg.minIns, cfg.maxIns);
      if (proc == nullptr) {
        std::cout << "Error: could not create process " << name << ".\n";
        continue;
      }

      scheduler->addProcess(proc);
      runScreenSession(proc);
    } else if (cmd.substr(0, 10) == "screen -r " && cmd.size() > 10) {
      std::string name = cmd.substr(10);
      std::shared_ptr<Process> proc = scheduler->findProcess(name);

      if (proc == nullptr || proc->isFinished()) {
        std::cout << "Process " << name << " not found.\n";
      } else {
        runScreenSession(proc);
      }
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
