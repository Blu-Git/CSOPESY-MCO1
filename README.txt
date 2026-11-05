CSOPESY MCO1 - OS Emulator/Process Scheduler
===============================================

GROUP MEMBERS
  Chua, Keion
  Dela Cruz, Tremayne
  Perdon, Linus Carl
  Tengco, Martin

Section: S04
Submission Date: November 5, 2026


HOW TO BUILD
------------
Requirements:
  g++ with C++17 support (MinGW-w64 on Windows, GCC on Linux)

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
      -o csopesy
