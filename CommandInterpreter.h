#pragma once

#include "Console.h"
#include <functional>
#include <map>
#include <sstream>
#include <string>

// Maps command names to handler functions and dispatches input to them.
// Commands are registered from main() except for help()
class CommandInterpreter {
public:
  using Handler = std::function<void(const std::string &args)>;

  explicit CommandInterpreter(Console &console) : console(console) {
    registerCommand("help", "help - lists every command and what it does",
                     [this](const std::string &args) { help(args); });
  }

  // Adds a command. name is matched against the first word of the input;
  // description arg is what will be printed in help(). 
  void registerCommand(const std::string &name, const std::string &description,
                        Handler handler) {
    commands[name] = {description, std::move(handler)};
  }

  // Splits input into a command name and the remaining arguments, then runs the matching handler. 
  // Prints an error if nothing matches.
  void execute(const std::string &input) {
    std::string name = firstWord(input);
    if (name.empty())
      return;

    auto it = commands.find(name);
    if (it == commands.end()) {
      console.print("Unknown command: " + name);
      return;
    }
    it->second.handler(remainder(input));
  }

private:
  struct Command {
    std::string description;
    Handler handler;
  };

  Console &console;
  std::map<std::string, Command> commands;

  // Returns the first whitespace-delimited token of input.
  static std::string firstWord(const std::string &input) {
    std::istringstream iss(input);
    std::string word;
    iss >> word;
    return word;
  }

  // Returns everything after the first token, with leading spaces trimmed.
  static std::string remainder(const std::string &input) {
    std::string name = firstWord(input);
    size_t pos = input.find(name) + name.size();
    size_t start = input.find_first_not_of(' ', pos);
    return start == std::string::npos ? "" : input.substr(start);
  }

  // Prints every registered command with its description.
  void help(const std::string &args) {
    console.print("Available commands:");
    for (const auto &entry : commands)
      console.print("  " + entry.second.description);
  }
};