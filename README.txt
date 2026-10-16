CSOPESY SEMI-MAJOR OUTPUT 2 - DESKTOP-STYLE OS MOCK-UP

Contributors: 
  Carl Pauling
  Martin Tengco
  Tremayne Dela Cruz
  Keion Chua 

PROJECT OVERVIEW
This project is a desktop-style operating-system mock-up built with GLFW,
OpenGL, and Dear ImGui. It simulates a minimal desktop shell; it is not a
full operating system and does not report real system process usage.

RUBRIC FEATURES
- Full-window desktop wallpaper.
- Local real-time clock displayed in a fixed desktop corner.
- Fixed taskbar with buttons for three applications.
- Notes and Files applications with separate user interfaces.
- Task Manager window showing placeholder processes and dummy CPU and memory
  usage (with additional status, disk, and network columns).
- PWR button that shuts down the application.

ENTRY POINT AND SOURCE
The program entry point is main() in src/main.cpp.
Application windows and desktop code are in src/. Dear ImGui core and GLFW/
OpenGL backend source files are in imgui/.

RUNNING ON WINDOWS
Requirements:
- 64-bit MinGW-w64 g++ (Winlibs or an MSYS2 MinGW environment).
- Run the commands from the project root, where the assets/ folder is located.

Compile:
g++ -std=c++17 -O2 -Isrc -Iimgui -Iimgui\backends -Iglfw\include src\main.cpp src\AWindow.cpp src\Desktop.cpp src\FilesApp.cpp src\NotesApp.cpp src\Taskbar.cpp src\TaskManager.cpp imgui\imgui.cpp imgui\imgui_draw.cpp imgui\imgui_tables.cpp imgui\imgui_widgets.cpp imgui\backends\imgui_impl_glfw.cpp imgui\backends\imgui_impl_opengl3.cpp -Lglfw\lib -lglfw3 -lopengl32 -lgdi32 -luser32 -lshell32 -lwinmm -o DesktopGUI.exe

Run in PowerShell:
.\DesktopGUI.exe

RUNNING ON LINUX
This is a native Linux build. Install a C++ compiler, pkg-config, GLFW
development files, and OpenGL development files for your distribution.

Ubuntu / Debian:
sudo apt install g++ pkg-config libglfw3-dev libgl1-mesa-dev

Fedora / Nobara:
sudo dnf install gcc-c++ pkgconf-pkg-config glfw-devel mesa-libGL-devel

Arch Linux:
sudo pacman -S --needed base-devel pkgconf glfw mesa

Run these commands from the project root. Linux uses the system GLFW package;
the repository's glfw/lib/libglfw3.a is a Windows MinGW library and cannot be
used for a native Linux executable.

Compile:
g++ -std=c++17 -O2 -Isrc -Iimgui -Iimgui/backends src/main.cpp src/AWindow.cpp src/Desktop.cpp src/FilesApp.cpp src/NotesApp.cpp src/Taskbar.cpp src/TaskManager.cpp imgui/imgui.cpp imgui/imgui_draw.cpp imgui/imgui_tables.cpp imgui/imgui_widgets.cpp imgui/backends/imgui_impl_glfw.cpp imgui/backends/imgui_impl_opengl3.cpp $(pkg-config --cflags --libs glfw3) -lGL -ldl -pthread -o DesktopGUI

Run:
./DesktopGUI

RUNNING THE APPLICATION
- Run it from the project root so assets/wallpaper.jpg and the taskbar icons
  can be loaded using their relative paths.
- Open or hide an application by clicking its taskbar button.
- Click PWR to shut down the application.
- The Task Manager values are static dummy data, not live operating-system
  metrics.
