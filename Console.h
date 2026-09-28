#pragma once

#include <iostream>
#include <mutex>
#include <string>

class Console {
public:
  void printHeader() {
    std::lock_guard<std::mutex> lock(mtx);
    printHeaderContent();
  }

  // Called by Marquee on every frame.
  void showFrame(const std::string &newFrame) {
    std::lock_guard<std::mutex> lock(mtx);
    frame = newFrame;
    redraw();
  }

  // Called by InputHandler on every key press.
  void showTyped(const std::string &newTyped) {
    std::lock_guard<std::mutex> lock(mtx);
    typed = newTyped;
    redraw();
  }

  // Leaves the entered command on screen and starts a new line.
  void newLine() {
    std::lock_guard<std::mutex> lock(mtx);
    typed = "";
    std::cout << "\n";
    lastLength = 0;
    redraw();
  }

  // Prints a message, then redraws the bottom line under it.
  void print(const std::string &message) {
    std::lock_guard<std::mutex> lock(mtx);
    std::cout << "\r" << std::string(lastLength, ' ') << "\r" << message
              << "\n";
    lastLength = 0;
    redraw();
  }

  // TODO: clear the screen and call printHeader() again
  void clear() {
    std::lock_guard<std::mutex> lock(mtx);
    #ifdef _WIN32
        system("cls");
    #elif defined(__linux__) || defined(__APPLE__)
        system("clear");
    #endif
        printHeaderContent();

    frame = "";
    lastLength = 0; // Reset length so redraw() doesn't erase the new line
    redraw();
  }

private:
  std::mutex mtx;
  std::string frame;
  std::string typed;
  size_t lastLength = 0;

  void printHeaderContent() {
    std::cout << R"(
  ____ ____   ___  ____  _____ ______   __
 / ___/ ___| / _ \|  _ \| ____/ ___\ \ / /
| |   \___ \| | | | |_) |  _| \___ \\ V /
| |___ ___) | |_| |  __/| |___ ___) || |
 \____|____/ \___/|_|   |_____|____/ |_|
)" << "\n";
    std::cout << "Hello, Welcome to CSOPESY commandline!\n";
    std::cout << "Group developers:\nKeion Clei Chua\nLinus Carl "
                 "Perdon\nMartin Tengco\nTremayne Dela Cruz\n\n";
    std::cout << "Type 'exit' to quit, 'clear' to clear the screen\n\n";
  }

  // Rewrites the bottom line. Only call while mtx is locked.
  void redraw() {
    std::string line = frame + "  Command> " + typed;
    std::cout << "\r" << line;
    if (line.size() < lastLength) { // erase leftover characters
      size_t extra = lastLength - line.size();
      std::cout << std::string(extra, ' ') << std::string(extra, '\b');
    }
    std::cout << std::flush;
    lastLength = line.size();
  }
};
