#include "Desktop.h"
#include <GLFW/glfw3.h>
#include <ctime>

#define STB_IMAGE_IMPLEMENTATION
#include "stb_image.h"

// This loads the image file and copies to the GPU as a texture
void Desktop::loadWallpaper(const char *filePath) {
  int width, height, channels;
  unsigned char *pixels = stbi_load(filePath, &width, &height, &channels, 4);

  glGenTextures(1, &wallpaperTexture);
  glBindTexture(GL_TEXTURE_2D, wallpaperTexture);
  glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
  glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
  glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA, width, height, 0, GL_RGBA,
               GL_UNSIGNED_BYTE, pixels);

  stbi_image_free(pixels);
}

void Desktop::unloadWallpaper() { glDeleteTextures(1, &wallpaperTexture); }

void Desktop::draw() {
  ImVec2 screen = ImGui::GetIO().DisplaySize;

  // This is a plain window
  ImGui::SetNextWindowPos(ImVec2(0, 0));
  ImGui::SetNextWindowSize(screen);
  ImGui::PushStyleVar(ImGuiStyleVar_WindowPadding, ImVec2(0, 0));
  ImGui::PushStyleVar(ImGuiStyleVar_WindowBorderSize, 0.0f);
  ImGui::Begin("Desktop", NULL,
               ImGuiWindowFlags_NoDecoration | ImGuiWindowFlags_NoMove |
                   ImGuiWindowFlags_NoBringToFrontOnFocus);
  ImGui::PopStyleVar(2);

  // Wallpaper
  ImGui::Image((ImTextureID)wallpaperTexture, screen);

  std::time_t now = std::time(nullptr);
  const std::tm *localTime = std::localtime(&now);
  char clockText[16];
  if (localTime != nullptr &&
      std::strftime(clockText, sizeof(clockText), "%H:%M:%S", localTime) > 0) {
    const float fontSize = ImGui::GetFontSize();
    const ImVec2 textSize = ImGui::CalcTextSize(clockText);
    const ImVec2 padding(12.0f, 8.0f);
    const ImVec2 position(screen.x - textSize.x - padding.x * 2.0f - 20.0f,
                          20.0f);
    ImDrawList *foreground = ImGui::GetForegroundDrawList();
    foreground->AddRectFilled(
        position,
        ImVec2(position.x + textSize.x + padding.x * 2.0f,
               position.y + fontSize + padding.y * 2.0f),
        IM_COL32(8, 12, 20, 190), 8.0f);
    foreground->AddText(
        ImGui::GetFont(), fontSize,
        ImVec2(position.x + padding.x, position.y + padding.y),
        IM_COL32(255, 255, 255, 255), clockText);
  }

  ImGui::End();
}
