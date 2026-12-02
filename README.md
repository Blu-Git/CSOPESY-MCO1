# CSOPESY MCO2 - Multi-tasking OS

## Group Members

- Chua, Keion
- Dela Cruz, Tremayne
- Perdon, Linus Carl
- Tengco, Martin

**Section:** S04
**Submission Date:** December 2, 2026

## How to Build

### Requirements

- g++ with C++17 support (MinGW-w64 on Windows, GCC on Linux)

### Windows (Command Prompt / PowerShell)

```bat
build.bat
```

Manual build command:

```bat
g++ -std=c++17 -Wall -Wextra -O2 -Isrc ^
    src\main.cpp src\Initializer.cpp src\Instruction.cpp ^
    src\ProcessModel.cpp src\Scheduler.cpp src\ReportUtil.cpp ^
    -o csopesy.exe
```

### Linux / macOS

```bash
g++ -std=c++17 -Wall -Wextra -O2 -Isrc \
    src/main.cpp src/Initializer.cpp src/Instruction.cpp \
    src/ProcessModel.cpp src/Scheduler.cpp src/ReportUtil.cpp \
    -o csopesy -lpthread
```

## How to Run

| Platform      | Command       |
| ------------- | ------------- |
| Windows       | `csopesy.exe` |
| Linux / macOS | `./csopesy`   |

## Entry Point

`src/main.cpp` contains `main()` and `runScreenSession()`.

## Configuration File

`config.txt` must be in the folder you run the program from. Load it with the `initialize` command.

| Key                  | Type       | Range / Values     |
| -------------------- | ---------- | ------------------ |
| `num-cpu`            | `int`      | [1, 128]           |
| `scheduler`          | string     | `"fcfs"` or `"rr"` |
| `quantum-cycles`     | `uint32`   |                    |
| `batch-process-freq` | `uint32`   |                    |
| `min-ins`            | `uint32`   |                    |
| `max-ins`            | `uint32`   |                    |
| `delay-per-exec`     | `uint32`   |                    |
| `max-overall-mem`    | `uint32`   |                    |
| `mem-per-frame`      | `uint32`   |                    |
| `min-mem-per-proc`   | `uint32`   |                    |
| `max-mem-per-proc`   | `uint32`   |                    |