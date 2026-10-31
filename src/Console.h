#pragma once

#include <string>
#include <mutex>
#include <iostream>
#include <ctime>

// ============================================================
// Console.h  —  Role 1
// ============================================================
// Provides thread-safe console output utilities. All public
// methods use an internal static mutex so they are safe to
// call from multiple threads simultaneously.
//
// ALL FUNCTIONS IN THIS FILE ARE PRE-IMPLEMENTED.
// Role 1 only needs to update printHeader() developer names
// and the last-updated date before submission.
// ============================================================

class Console {
public:
    // --------------------------------------------------------
    // printHeader()
    // Clears nothing — just prints the ASCII banner, welcome
    // message, developer names, and last-updated date.
    // Called once at startup and again after every 'clear'.
    //
    // TODO (Role 1): Update the developer names and last-
    //   updated date inside printHeader() before submission.
    // --------------------------------------------------------
    static void printHeader();

    // --------------------------------------------------------
    // clear()
    // Cross-platform screen clear (cls on Windows, clear on
    // Linux/macOS). Does NOT call printHeader() itself; the
    // caller (main.cpp) is responsible for calling printHeader
    // after clear() if needed.
    // --------------------------------------------------------
    static void clear();

    // --------------------------------------------------------
    // print(message)
    // Thread-safe line print. Appends a newline automatically.
    // @param message  The string to print to stdout.
    // --------------------------------------------------------
    static void print(const std::string& message);

    // --------------------------------------------------------
    // getTimestamp()
    // Returns the current local time as a formatted string.
    // Format: "MM/DD/YYYY HH:MM:SSAM" (e.g. "10/31/2026 11:45:03AM")
    // Used by PrintCommand and addLog() to timestamp log entries.
    // @return  Formatted timestamp string.
    // --------------------------------------------------------
    static std::string getTimestamp();

private:
    static std::mutex consoleMutex; // Protects all stdout operations
};


// ============================================================
// IMPLEMENTATIONS (header-only helpers — pre-implemented)
// ============================================================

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
Welcome to CSOPESY Emulator!

Developers:
[TODO: Member 1 Name]
[TODO: Member 2 Name]
[TODO: Member 3 Name]
[TODO: Member 4 Name]

Last updated: [TODO: MM-DD-YYYY]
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

inline void Console::print(const std::string& message) {
    std::lock_guard<std::mutex> lock(consoleMutex);
    std::cout << message << std::endl;
}

inline std::string Console::getTimestamp() {
    std::lock_guard<std::mutex> lock(consoleMutex);
    time_t now = time(nullptr);
    tm* local = localtime(&now);
    char buffer[32];
    strftime(buffer, sizeof(buffer), "%m/%d/%Y %I:%M:%S%p", local);
    return std::string(buffer);
}
