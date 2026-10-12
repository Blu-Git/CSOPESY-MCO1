#pragma once
#include "AWindow.h"

// placeholder app: a file list with dummy entries
class FilesApp : public AWindow {
public:
  FilesApp();
  void draw() override;

private:
  int selectedRow = -1;
};
