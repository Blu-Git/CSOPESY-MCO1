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
const bool WRITE_LOGS = true; // NOTE: change to false for the MP!!!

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

// ============================================================
// MEMBER 2: Scheduler thread
// ============================================================

// TODO: Write a function called void schedulerLoop().
// Its job: whenever a core is free, give it the process that has waited the
// longest.
//
//   1. Write a while loop that keeps going as long as `running` is true.
//   2. Inside the loop, open a { } block and make this its first line:
//        std::lock_guard<std::mutex> lock(mtx);
//      This locks mtx, and it unlocks by itself when the } is reached.
//   3. Inside that block, write a for loop with i going from 0 to NUM_CORES
//   - 1.
//   4. In the for loop, check both of these:
//        cores[i] == nullptr       (core i is free)
//        !readyQueue.empty()       (a process is waiting)
//   5. If both are true:
//        Save readyQueue.front() into Process* p. This is the oldest waiting
//        process. Call readyQueue.pop_front() to remove it from the queue. Set
//        p->coreId = i. Set cores[i] = p. Core i now owns this process.
//   6. After the } block, sleep for 10 ms:
//        std::this_thread::sleep_for(std::chrono::milliseconds(10));
//      Without this, the loop spins nonstop and eats your real CPU.
//
// Never sort the queue. Always taking from the front is what makes this FCFS.

void schedulerLoop() {
  while (running) {
    { // block to lock and unlock mtx
      std::lock_guard<std::mutex> lock(mtx);

      for (int i = 0; i < NUM_CORES - 1; i++) {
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

// ============================================================
// MEMBER 3: Core worker threads
// ============================================================

// TODO: Write a function called void coreWorker(int coreId).
// Its job: act as one CPU core. It runs its process one command at a time until
// the process is done.
//
//   1. Write a while loop that keeps going as long as `running` is true.
//   2. Make a variable: Process* p = nullptr;
//   3. Open a { } block, lock mtx with std::lock_guard, and set p =
//   cores[coreId];
//      Only lock long enough to see which process this core was given.
//   4. If p is nullptr, this core has nothing to do yet:
//        Sleep for 10 ms, then write continue; to go back to the top of the
//        loop.
//   5. Call p->executeNext(coreId);
//      This runs ONE print command (waits 50 ms and writes one line to the log
//      file). Do NOT lock mtx around this, or every other thread freezes for 50
//      ms.
//   6. If p->isFinished() is true:
//        Open a { } block and lock mtx with std::lock_guard.
//        Call finished.push_back(p); so it shows under "Finished processes".
//        Set cores[coreId] = nullptr; so this core is free again.
//      The scheduler will notice the free core and hand it the next process.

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

// ============================================================
// MEMBER 4: screen -ls
// ============================================================

// TODO: Write a function called void screenLs().
// Its job: print what each core is running and which processes are done, like
// the reference picture.
//
//   1. Make the first line std::lock_guard<std::mutex> lock(mtx); so nothing
//   changes while you print.
//   2. Print "--------------------------------------" and then "Running
//   processes:".
//   3. Loop i from 0 to NUM_CORES - 1. Skip core i if cores[i] is nullptr.
//      Otherwise set Process* p = cores[i]; and print one line with:
//        p->name, then "(" p->createdAt ")", then "Core: " i, then p->counter "
//        / " p->commands.size()
//      Example: screen_01   (10/16/2026 02:55:04PM)   Core: 0   37 / 100
//   4. Print an empty line and then "Finished processes:".
//   5. Loop over every Process* p in finished and print one line with:
//        p->name, then "(" p->createdAt ")", then "Finished", then
//        p->commands.size() " / " p->commands.size()
//      Example: screen_01   (10/16/2026 02:55:04PM)   Finished   100 / 100
//   6. Print "--------------------------------------" again.
//   Tip: write std::left << std::setw(12) before p->name so the columns line
//   up.

// ============================================================
// MEMBER 4: main()
// ============================================================

int main() {
  // TODO 1: Create the 10 processes. The order you add them is the FCFS order.
  //   Write a for loop with i going from 1 to NUM_PROCESSES.
  //   Inside, make a std::ostringstream name; and write:
  //     name << "screen_" << std::setw(2) << std::setfill('0') << i;
  //   This turns 1 into "screen_01" and 10 into "screen_10".
  //   Then call readyQueue.push_back(createProcess(i, name.str()));

  // TODO 2: Start the threads.
  //   Start the scheduler with: std::thread scheduler(schedulerLoop);
  //   Make an empty list: std::vector<std::thread> workers;
  //   Loop i from 0 to NUM_CORES - 1 and call
  //   workers.push_back(std::thread(coreWorker, i)); You now have 1 scheduler
  //   thread and 4 core threads running at the same time.

  // TODO 3: Read the user's commands.
  //   Make a std::string cmd;
  //   Write a while (true) loop.
  //   Inside, print "root:\\> " (two backslashes in code show as one on
  //   screen). Read the whole line with std::getline(std::cin, cmd); If cmd ==
  //   "screen -ls", call screenLs(); Else if cmd == "exit", write break; to
  //   leave the loop. Else print "Unknown command: " and then cmd.

  // TODO 4: Close everything properly.
  //   Set running = false; This makes the scheduler and core loops stop.
  //   Call scheduler.join(); to wait for the scheduler thread to end.
  //   Loop over workers and call .join() on each one.
  //   If you skip a join, the program crashes when it closes.

  return 0;
}

// ============================================================
// FINAL CHECKS (everyone)
// ============================================================

// TODO: Before recording, confirm these.
//   Check that screen_01.txt to screen_10.txt exist and each has 100 lines.
//   Check that screen_01 to screen_04 start first on Core 0 to 3.
//   Check that each file uses only one core.
//   Check that "exit" closes without crashing.

// TODO: Record one uncut video.
//   Set the recording to 480p-720p and keep it under 1 GB. Make the IDE font
//   large. Press Run, type "screen -ls" every 1-2 seconds until all 10 are
//   finished, then type "exit". ZIP the 10 .txt files from that run.

// TODO: After grading, set WRITE_LOGS to false for the machine project.
