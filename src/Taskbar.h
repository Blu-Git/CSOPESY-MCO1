#pragma once
#include "AWindow.h"
#include <string>
#include <vector>

class Taskbar {
public:
  bool powerButtonPressed = false;

  // adds a button that opens/closes the given window
  void addIcon(const char *label, const char *name, AWindow *window);
  void draw();

private:
  struct TaskbarIcon {
    std::string label; // text shown on the button
    std::string name;  // tooltip
    AWindow *window;
  };

  void drawSystemTray();

  std::vector<TaskbarIcon> taskbarIcons;
};
