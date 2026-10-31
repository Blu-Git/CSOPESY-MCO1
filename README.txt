CSOPESY MCO1 - OS Emulator / Process Scheduler
===============================================
Group Members:
  [TODO: Member 1 Name]
  [TODO: Member 2 Name]
  [TODO: Member 3 Name]
  [TODO: Member 4 Name]

Section: [TODO: Section]
Submission Date: [TODO: Date]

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
