#include "Desktop.h"
#include <GLFW/glfw3.h>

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

  // PWR button position (FEEL FREE TO MODIFY THIS)
  ImGui::SetCursorPos(ImVec2(screen.x - 75, screen.y - 47));
  ImGui::PushStyleColor(ImGuiCol_Button, ImVec4(0.6f, 0.1f, 0.1f, 1.0f)); // red
  ImGui::PushStyleColor(ImGuiCol_ButtonHovered,
                        ImVec4(0.8f, 0.15f, 0.15f, 1.0f)); // lighter red
  if (ImGui::Button("PWR", ImVec2(60, 35))) {
    powerButtonPressed = true;
  }
  ImGui::PopStyleColor(2);
  ImGui::SetItemTooltip("Shut down");

  ImGui::End();
}
