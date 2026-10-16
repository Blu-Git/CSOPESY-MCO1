#pragma once
#include "imgui.h"

class Desktop {
public:

  void loadWallpaper(const char *filePath);
  void unloadWallpaper();
  void draw();

private:
  unsigned int wallpaperTexture = 0;
};
