#pragma once
#include "AWindow.h"
#include <string>
#include <vector>

class Taskbar {
public:
  bool powerButtonPressed = false;

  // adds a button that opens/closes the given window
  void addIcon(const char *name, const char *iconPath, AWindow *window);
  void unloadIcons();
  void draw();

private:
  struct TaskbarIcon {
    std::string name;     // tooltip
    unsigned int texture; // 0 if the image failed to load
    AWindow *window;
  };


  void drawSystemTray();

  std::vector<TaskbarIcon> taskbarIcons;
};
