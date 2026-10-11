#pragma once
#include "AWindow.h"

// placeholder text pad
class NotesApp : public AWindow {
public:
  NotesApp();
  void draw() override;

private:
  char text[1024] = "Welcome to Notes!\n\nThis is a placeholder app.";
};
