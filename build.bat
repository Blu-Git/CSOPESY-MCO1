@echo off
echo Building CSOPESY MO2 (Multitasking OS with Memory Management)...
g++ -std=c++17 -Wall -Wextra -O2 -Isrc ^
    src\main.cpp ^
    src\Initializer.cpp ^
    src\Instruction.cpp ^
    src\ProcessModel.cpp ^
    src\Scheduler.cpp ^
    src\ReportUtil.cpp ^
    src\MemoryManager.cpp ^
    -o csopesy.exe
if %ERRORLEVEL% == 0 (
    echo Build successful! Run with: csopesy.exe
) else (
    echo Build failed. Check errors above.
)
