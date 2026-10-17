	/*
 *   Member 1: Commands + Process
 *   Member 2: Scheduler thread
 *   Member 3: Core worker threads
 *   Member 4: screen -ls, main(), video + ZIP
 *
 *
 * REFERENCES
 *   std::thread     https://en.cppreference.com/w/cpp/thread/thread
 *   std::mutex      https://en.cppreference.com/w/cpp/thread/mutex
 *   std::lock_guard https://en.cppreference.com/w/cpp/thread/lock_guard
 *   std::atomic     https://en.cppreference.com/w/cpp/atomic/atomic
 *   sleep_for       https://en.cppreference.com/w/cpp/thread/sleep_for
 *   std::deque      https://en.cppreference.com/w/cpp/container/deque
 *   std::ofstream   https://en.cppreference.com/w/cpp/io/basic_ofstream
 *   std::strftime   https://en.cppreference.com/w/cpp/chrono/c/strftime
 *   std::setw       https://en.cppreference.com/w/cpp/io/manip/setw
 *
 * ALGORITHM REFERENCES
 *   FCFS scheduling (Member 2)
 * https://www.geeksforgeeks.org/first-come-first-serve-cpu-scheduling-non-preemptive/
 *   Scheduling basics, FIFO (OSTEP)
 * https://pages.cs.wisc.edu/~remzi/OSTEP/cpu-sched.pdf Multi-core, shared queue
 * (OSTEP)  https://pages.cs.wisc.edu/~remzi/OSTEP/cpu-sched-multi.pdf Locks /
 * mutexes (OSTEP) https://pages.cs.wisc.edu/~remzi/OSTEP/threads-locks.pdf xv6
 */

#include <atomic>
#include <chrono>
#include <ctime>
#include <deque>
#include <fstream>
#include <iomanip>
#include <iostream>
#include <mutex>
#include <sstream>
#include <string>
#include <thread>
#include <vector>

const int NUM_CORES = 4;
const int NUM_PROCESSES = 10;
const int PRINTS_PER_PROCESS = 100;
const int DELAY_MS = 50;      // This is for how long one instruction takes
const bool WRITE_LOGS = false; // NOTE: change to false for the MP!!!

std::mutex timeMutex;

// Returns the time as "MM/DD/YYYY HH:MM:SSAM".
std::string getTimestamp() {
  std::lock_guard<std::mutex> lock(timeMutex);

  time_t now = time(nullptr);
  tm *local = localtime(&now);

  char buffer[32];
  strftime(buffer, sizeof(buffer), "%m/%d/%Y %I:%M:%S%p", local);
  return std::string(buffer);
}

// Base class for every instruction a process can run.
class ICommand {
public:
  virtual void execute(int coreId) = 0;
};

class PrintCommand : public ICommand {
public:
  std::string message;
  std::string logFile;

  PrintCommand(std::string message, std::string logFile) {
    this->message = message;
    this->logFile = logFile;
  }

  void execute(int coreId) override {
    std::this_thread::sleep_for(std::chrono::milliseconds(DELAY_MS));

    if (WRITE_LOGS) {
      std::ofstream file(logFile, std::ios::app);
      file << "(" << getTimestamp() << ") Core:" << coreId << " \"" << message
           << "\"\n";
    }
  }
};

// Process control block
class Process {
public:
  int pid;
  std::string name;
  std::string createdAt;
  int coreId = -1;
  std::atomic<int> counter{
      0}; // program counter; atomic because screen -ls reads it
  std::vector<ICommand *> commands;

  Process(int pid, std::string name) {
    this->pid = pid;
    this->name = name;
    this->createdAt = getTimestamp();
  }

  // Runs the current command, then moves to the next one.
  void executeNext(int coreId) {
    commands[counter]->execute(coreId);
    counter++;
  }

  bool isFinished() { return counter >= (int)commands.size(); }
};

// Builds one process test case (log file and 100 print commands)
Process *createProcess(int pid, std::string name) {
  Process *p = new Process(pid, name);
  std::string logFile = name + ".txt";

  if (WRITE_LOGS) {
    std::ofstream file(logFile);
    file << "Process name: " << name << "\n";
    file << "Logs:\n\n";
  }

  for (int i = 0; i < PRINTS_PER_PROCESS; i++) {
    p->commands.push_back(
        new PrintCommand("Hello world from " + name + "!", logFile));
  }

  return p;
}

// NOTE: THIS IS THESHARED DATA
// (every thread uses these so lock mtx before touching them)

std::mutex mtx;
std::deque<Process *> readyQueue; // processes waiting for a core
std::vector<Process *> cores(NUM_CORES,
                             nullptr); // nullptr means the core is free
std::vector<Process *> finished;       // in the order they finished
std::atomic<bool> running{true};       // set to false on "exit"

void schedulerLoop() {
  while (running) {
    { // block to lock and unlock mtx
      std::lock_guard<std::mutex> lock(mtx);

      for (int i = 0; i < NUM_CORES; i++) {
        if (cores[i] == nullptr && !readyQueue.empty()) {
          Process* p = readyQueue.front();
          readyQueue.pop_front();
          p->coreId = i;
          cores[i] = p;
        }
      }
    }
    
    std::this_thread::sleep_for(std::chrono::milliseconds(10));
  }
}

void coreWorker(int coreID) {
  while(running){
    Process* p = nullptr;
    {
      std::lock_guard<std::mutex> lock(mtx);
      p = cores[coreID];
    }

    if(p == nullptr){
      std::this_thread::sleep_for(std::chrono::milliseconds(10));
      continue;
    }

    p->executeNext(coreID);

    if(p->isFinished()){
      std::lock_guard<std::mutex> lock(mtx);
      finished.push_back(p);
      cores[coreID] = nullptr;
    }
  }
}

void screenLs() {
  std::lock_guard<std::mutex> lock(mtx);

  std::cout << "--------------------------------------\n";
  std::cout << "Running processes:\n";

  for (int i = 0; i < NUM_CORES; i++) {
    if (cores[i] == nullptr) {
      continue;
    }

    Process *p = cores[i];
    std::cout << std::left << std::setw(12) << p->name << "(" << p->createdAt
              << ")   Core: " << i << "   " << p->counter << " / "
              << p->commands.size() << "\n";
  }

  std::cout << "\nFinished processes:\n";

  for (Process *p : finished) {
    std::cout << std::left << std::setw(12) << p->name << "(" << p->createdAt
              << ")   Finished   " << p->commands.size() << " / "
              << p->commands.size() << "\n";
  }

  std::cout << "--------------------------------------\n";
}

int main() {
    for (int i = 1; i <= NUM_PROCESSES; i++) {
    std::ostringstream name;
    name << "screen_" << std::setw(2) << std::setfill('0') << i;
    readyQueue.push_back(createProcess(i, name.str()));
  }

  std::thread scheduler(schedulerLoop);
  std::vector<std::thread> workers;
  for (int i = 0; i < NUM_CORES; i++) {
    workers.push_back(std::thread(coreWorker, i));
  }

  std::string cmd;
  while (true) {
    std::cout << "root:\\> ";
    if (!std::getline(std::cin, cmd)) {
      break; // stdin closed (Ctrl+D / Ctrl+Z), avoids an infinite loop
    }

    if (cmd == "screen -ls") {
      screenLs();
    } else if (cmd == "exit") {
      break;
    } else {
      std::cout << "Unknown command: " << cmd << "\n";
    }
  }

  running = false;
  scheduler.join();
  for (std::thread &w : workers) {
    w.join();
  }

  return 0;
}
