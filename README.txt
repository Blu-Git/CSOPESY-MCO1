CSOPESY MCO2 - Multi-tasking OS
===============================================
Group Members:
  Chua, Keion
  Dela Cruz, Tremayne
  Pauling, Carl
  Tengco, Martin

Section: S04
Submission Date: December 2, 2026

----------------------------------------------
HOW TO BUILD
----------------------------------------------
Requirements:
  - g++ with C++17 support (MinGW-w64 on Windows, GCC on Linux)

Windows (Command Prompt / PowerShell):
  build.bat

Manual build command:
  g++ -std=c++17 -Wall -Wextra -O2 -Isrc ^
      src\main.cpp src\Initializer.cpp src\Instruction.cpp ^
      src\ProcessModel.cpp src\Scheduler.cpp src\ReportUtil.cpp ^
      -o csopesy.exe

Linux / macOS:
  g++ -std=c++17 -Wall -Wextra -O2 -Isrc \
      src/main.cpp src/Initializer.cpp src/Instruction.cpp \
      src/ProcessModel.cpp src/Scheduler.cpp src/ReportUtil.cpp \
      -o csopesy -lpthread

----------------------------------------------
HOW TO RUN
----------------------------------------------
  csopesy.exe          (Windows)
  ./csopesy            (Linux/macOS)

----------------------------------------------
ENTRY POINT
----------------------------------------------
  src/main.cpp — contains main() and runScreenSession()

----------------------------------------------
CONFIGURATION FILE
----------------------------------------------
  config.txt — must be in the same directory as the executable.
  Load it with the 'initialize' command.

  Keys:
    num-cpu           <int>     [1, 128]
    scheduler         "fcfs" | "rr"
    quantum-cycles    <uint32>
    batch-process-freq <uint32>
    min-ins           <uint32>
    max-ins           <uint32>
    delay-per-exec    <uint32>
    max-overall-mem   <uint32>
    mem-per-frame     <uint32>
    min-mem-per-proc  <uint32>
    max-mem-per-proc  <uint32>
