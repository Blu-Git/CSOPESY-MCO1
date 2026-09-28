#pragma once

#include "Console.h"
#include <atomic>
#include <chrono>
#include <mutex>
#include <string>
#include <thread>

// Scrolls text on its own thread.
class Marquee {
public:
  explicit Marquee(Console &console) : console(console) {}

  // Thread loop: shows the next frame every speedMs until shutdown().
  void run() {
    while (active) {
      if (running)
        console.showFrame(nextFrame());
      std::this_thread::sleep_for(std::chrono::milliseconds(speedMs));
    }
  }

  void start() { running = true; }
  void stop() { running = false; }
  void shutdown() { active = false; }

  void setText(const std::string &newText) {
    if (newText.empty())
      return;
    std::lock_guard<std::mutex> lock(mtx);
    text = newText + "   "; // gap before the text repeats
    position = 0;
  }

  void setSpeed(int ms) {
    if (ms > 0)
      speedMs = ms;
  }

private:
  Console &console;
  std::mutex mtx;
  std::string text = "Welcome to CSOPESY!   ";
  int position = 0;
  std::atomic<int> speedMs{100};
  std::atomic<bool> running{false};
  std::atomic<bool> active{true};

  // Returns the text rotated left by one more character each call.
  std::string nextFrame() {
    std::lock_guard<std::mutex> lock(mtx);
    std::string frame = text.substr(position) + text.substr(0, position);
    position = (position + 1) % text.size();
    return frame;
  }
};
