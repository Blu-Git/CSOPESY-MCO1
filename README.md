# CSOPESY-MCO1

## Project: Marquee Operator

This project is a small Windows console application that combines a live scrolling marquee with a command-driven interface. The program displays a welcome banner, animates a rotating text message, and accepts simple commands typed by the user.

## Features

- Animated marquee text displayed in the console
- Command prompt at the bottom of the screen
- Keyboard input handling using Windows console polling
- Built-in command interpreter with command registration and help output
- Commands for controlling the marquee and the console session

## Built-in commands

The application supports the following commands:

- `help` - lists all registered commands and their descriptions
- `exit` - closes the running program
- `start_marquee` - starts the marquee animation
- `stop_marquee` - stops the marquee animation
- `set_text <text>` - updates the marquee text
- `set_speed <integer>` - sets the animation delay in milliseconds
- `clear` - clears the console and redraws the banner

## Program structure

The project is organized around a single entry point in [main.cpp](main.cpp) and several class-based headers:

- [Console.h](Console.h) - handles banner rendering, command prompt display, and screen redraws
- [InputHandler.h](InputHandler.h) - reads keystrokes without blocking the marquee thread
- [Marquee.h](Marquee.h) - runs the marquee text animation in a background thread
- [CommandInterpreter.h](CommandInterpreter.h) - parses and dispatches commands

## How it works

1. The program initializes the console, marquee, input handler, and command interpreter.
2. The welcome banner is printed.
3. The marquee thread starts running and updates the frame periodically.
4. The input loop listens for key presses and sends completed lines to the command interpreter.
5. Matching commands execute their registered handlers and update the console or marquee state.

## Build and run

This project is intended for a local console environment and can be run from multiple setups. The exact source path will vary from machine to machine, so use the folder that contains `main.cpp` instead of hard-coding any one absolute path.

### 1. Run from VS Code

1. Open the project folder in VS Code.
2. Open a terminal in VS Code: Terminal > New Terminal.
3. Navigate to the project directory if needed:

```powershell
cd path\to\your\project\folder
```

4. Compile the program:

```powershell
gcc -x c++ main.cpp -std=c++17 -lstdc++ -o csopesy_mco1.exe
```

5. Run the executable:

```powershell
.\csopesy_mco1.exe
```

If the app is still running from a previous build, end it first:

```powershell
taskkill /F /IM csopesy_mco1.exe
```

### 2. Run from Windows Command Prompt or PowerShell

From a standard Windows terminal:

```powershell
cd path\to\your\project\folder
gcc -x c++ main.cpp -std=c++17 -lstdc++ -o csopesy_mco1.exe
csopesy_mco1.exe
```

If your system has `g++` installed instead of `gcc`, you may also use:

```powershell
g++ main.cpp -std=c++17 -o csopesy_mco1.exe
csopesy_mco1.exe
```

### 3. Run from a Linux terminal

The project uses Windows console behavior (`conio.h`, `_kbhit()`, `_getch()`), so it is not fully portable to Linux without a Windows-compatible console environment. However, if the tester is using a Linux shell with MinGW installed, they can cross-compile it like this:

```bash
cd /path/to/your/project
x86_64-w64-mingw32-g++ main.cpp -std=c++17 -o csopesy_mco1.exe
wine ./csopesy_mco1.exe
```

If the tester is running a native Linux environment without MinGW or Wine, the project will not run as written because it depends on Windows console APIs.

### 4. General note for all platforms

- Replace `path\to\your\project\folder` or `/path/to/your/project` with the actual location of the repo on the machine being used.
- If `gcc` is unavailable but MinGW is installed, use the same command with the local GCC executable path or the MinGW toolchain environment.
- If a previous executable is still open, terminate it before recompiling.

## Notes

- This is a small console app and not a GUI application.
- It uses Windows console APIs and the `conio.h` input functions, so it is intended primarily for Windows builds.
- The project is implemented as a single translation unit with header-defined classes, which is common in short C++ class exercises.