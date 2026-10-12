#pragma once
#include "imgui.h"
#include <string>

// base class for every window on the desktop (apps, task manager, etc.)
class AWindow {
public:
  AWindow(const std::string &name, ImVec2 pos, ImVec2 size)
      : windowName(name), defaultPos(pos), defaultSize(size), isVisible(false) {
  }
  virtual ~AWindow() = default;

  // subclasses must implement their own UI here
  virtual void draw() = 0;

  void show() { isVisible = true; }
  void hide() { isVisible = false; }
  bool isShown() const { return isVisible; }

protected:
  // returns false if the window is hidden or collapsed (skip drawing)
  bool beginWindow();
  void endWindow();

  std::string windowName;
  ImVec2 defaultPos;
  ImVec2 defaultSize;
  bool isVisible;
};
