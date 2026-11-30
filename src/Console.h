#pragma once

#include <cstdlib>
#include <ctime>
#include <iostream>
#include <mutex>
#include <string>

/**
 * @file Console.h
 * @brief Thread-safe console output, screen clearing, and ASCII banner header.
 * @author Role 1
 */
class Console {
public:
  /**
   * @brief Prints the ASCII art banner and project/developer information.
   */
  static void printHeader();

  /**
   * @brief Clears the console screen (cross-platform: "cls" on Windows, "clear"
   * on POSIX).
   */
  static void clear();

  /**
   * @brief Thread-safely prints a line of text to standard output.
   * @param message Text string to output.
   */
  static void print(const std::string &message);

  /**
   * @brief Generates a formatted current timestamp string: "MM/DD/YYYY
   * HH:MM:SSAM/PM".
   * @return std::string Formatted timestamp.
   */
  static std::string getTimestamp();

private:
  static std::mutex consoleMutex;
};

inline std::mutex Console::consoleMutex;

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
Welcome to CSOPESY Multitasking OS Emulator (MO2)!

Developers:
Chua, Keion
Dela Cruz, Tremayne
Perdon, Linus Carl
Tengco, Martin

Last updated: 11-21-2026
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
