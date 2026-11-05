#pragma once

#include <cstdlib>
#include <ctime>
#include <iostream>
#include <mutex>
#include <string>

class Console {
public:
  static void printHeader();
  static void clear();
  static void print(const std::string &message);
  static std::string getTimestamp(); // FORMAT: "MM/DD/YYYY HH:MM:SSAM"

private:
  static std::mutex consoleMutex;
};

inline std::mutex Console::consoleMutex;

// TODO: bump the last-updated date before submitting.
inline void Console::printHeader() {
  std::lock_guard<std::mutex> lock(consoleMutex);
  std::cout << R"(
  _____ _____ _____ _____  ______ _____ ___   __
 / ____/ ____/ _  \  __ \ |  ___/ ____/\ \ / /
| |   | (___| | | | |__) || |__ | (___  \ V /
| |    \___ \| | | |  ___/ |  __|\___  \  | |
 \ \___ ___) | |_| | |     | |___ ___) | | |
  \____/____/ \___/|_|     |_____/____/  |_|
------------------------------------------------
Welcome to CSOPESY Emulator!

Developers:
Linus Carl Perdon
Martin Tengco
Keion Chua
Tremayne Dela Cruz

Last updated: 11-04-2026
------------------------------------------------
)";
}

inline void Console::clear() {
  std::lock_guard<std::mutex> lock(consoleMutex);
#if defined(_WIN32) || defined(_WIN64)
  system("cls");
#else
  system("clear");
#endif
}

inline void Console::print(const std::string &message) {
  std::lock_guard<std::mutex> lock(consoleMutex);
  std::cout << message << std::endl;
}

inline std::string Console::getTimestamp() {
  std::lock_guard<std::mutex> lock(consoleMutex);
  time_t now = time(nullptr);
  tm *local = localtime(&now);
  char buffer[32];
  strftime(buffer, sizeof(buffer), "%m/%d/%Y %I:%M:%S%p", local);
  return std::string(buffer);
}
