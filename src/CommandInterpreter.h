#pragma once

#include <string>
#include <map>
#include <functional>
#include <sstream>
#include <iostream>

// ============================================================
// CommandInterpreter.h  —  Role 1
// ============================================================
// A generic command dispatcher. Commands are registered as
// name → (description, handler) entries. When execute() is
// called with user input, the first word is used as the key
// to look up and invoke the matching handler.
//
// Usage pattern in main.cpp:
//   CommandInterpreter ci;
//   ci.registerCommand("screen", "...", [&](const std::string& args){ ... });
//   ci.execute(userInput);  // Dispatches to the right handler
//
// ALL FUNCTIONS IN THIS FILE ARE PRE-IMPLEMENTED.
// Role 1 uses this class in main.cpp — no edits needed here.
// ============================================================

class CommandInterpreter {
public:
    using Handler = std::function<void(const std::string& args)>;

    // --------------------------------------------------------
    // registerCommand(name, description, handler)
    // Registers a command. 'name' is matched against the first
    // word of user input. 'description' appears in help().
    // @param name         Command keyword (e.g. "screen")
    // @param description  Human-readable help text
    // @param handler      Callback receiving everything after
    //                     the first word as 'args'
    // --------------------------------------------------------
    void registerCommand(const std::string& name,
                         const std::string& description,
                         Handler handler) {
        commands[name] = {description, std::move(handler)};
    }

    // --------------------------------------------------------
    // execute(input)
    // Splits input into first-word command + rest args, then
    // invokes the matching handler. Prints an error if the
    // command is not recognized.
    // @param  input  Raw user input line
    // @return true if a handler was found and called, else false
    // --------------------------------------------------------
    bool execute(const std::string& input) {
        std::string name = firstWord(input);
        if (name.empty()) return false;

        auto it = commands.find(name);
        if (it == commands.end()) {
            std::cout << "Unknown command: " << name << "\n";
            return false;
        }

        it->second.handler(remainder(input));
        return true;
    }

    // --------------------------------------------------------
    // printHelp()
    // Prints all registered command names and their descriptions.
    // --------------------------------------------------------
    void printHelp() const {
        std::cout << "Available commands:\n";
        for (const auto& entry : commands) {
            std::cout << "  " << entry.first
                      << " - " << entry.second.description << "\n";
        }
    }

private:
    struct CommandEntry {
        std::string description;
        Handler handler;
    };

    std::map<std::string, CommandEntry> commands;

    // Returns the first whitespace-delimited token of input.
    static std::string firstWord(const std::string& input) {
        std::istringstream iss(input);
        std::string word;
        iss >> word;
        return word;
    }

    // Returns everything after the first token, with leading spaces trimmed.
    static std::string remainder(const std::string& input) {
        std::string name = firstWord(input);
        size_t pos   = input.find(name) + name.size();
        size_t start = input.find_first_not_of(' ', pos);
        return start == std::string::npos ? "" : input.substr(start);
    }
};
