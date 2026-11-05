#pragma once

#include <functional>
#include <iostream>
#include <map>
#include <sstream>
#include <string>

// Registers commands by name and dispatches on the first word of the input.
// Not used by main.cpp, which matches commands with an if / else chain.

class CommandInterpreter {
public:
  using Handler = std::function<void(const std::string &args)>;

  void registerCommand(const std::string &name, const std::string &description,
                       Handler handler) {
    commands[name] = {description, std::move(handler)};
  }

  bool execute(const std::string &input) {
    std::string name = firstWord(input);
    if (name.empty())
      return false;

    auto it = commands.find(name);
    if (it == commands.end()) {
      std::cout << "Unknown command: " << name << "\n";
      return false;
    }

    it->second.handler(remainder(input));
    return true;
  }

  void printHelp() const {
    std::cout << "Available commands:\n";
    for (const auto &entry : commands) {
      std::cout << "  " << entry.first << " - " << entry.second.description
                << "\n";
    }
  }

private:
  struct CommandEntry {
    std::string description;
    Handler handler;
  };

  std::map<std::string, CommandEntry> commands;

  static std::string firstWord(const std::string &input) {
    std::istringstream iss(input);
    std::string word;
    iss >> word;
    return word;
  }

  static std::string remainder(const std::string &input) {
    std::string name = firstWord(input);
    size_t pos = input.find(name) + name.size();
    size_t start = input.find_first_not_of(' ', pos);
    return start == std::string::npos ? "" : input.substr(start);
  }
};
