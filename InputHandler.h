#pragma once

#include "Console.h"
#include <cctype>
#include <conio.h>
#include <string>

// Reads keys without blocking so the marquee keeps moving while typing.
// NOTE THIS ONLY WORKS FOR WINDOWS
class InputHandler {
public:
  explicit InputHandler(Console &console) : console(console) {}

  // Checks for one key press.
  // Returns true and fills line when Enter is pressed.
  bool poll(std::string &line) {
    if (!_kbhit())
      return false;

    int key = _getch();

    // Handle non-alphanumeric keys
    if (key == 0 || key == 224) {
      _getch();
      return false;
    }

    if (key == '\r') {
      line = typed;
      typed = "";
      console.newLine();
      return true;
    }

    if (key == '\b' && !typed.empty())
      typed.pop_back();
    else if (isprint(key))
      typed += static_cast<char>(key);

    console.showTyped(typed);
    return false;
  }

private:
  Console &console;
  std::string typed;
};
