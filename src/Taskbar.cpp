#include "Taskbar.h"
#include <GLFW/glfw3.h>
#include <iostream>
#include "stb_image.h"

// NOTE: FEEL FREE TO MODIFY THESE
const float TASKBAR_HEIGHT = 50.0f;
const float TASKBAR_MARGIN = 15.0f;
const float TASKBAR_ICON_SIZE = 32.0f;
const float TASKBAR_ICON_PADDING = 4.0f;
const float TASKBAR_ICON_Y =
    (TASKBAR_HEIGHT - (TASKBAR_ICON_SIZE + TASKBAR_ICON_PADDING * 2)) / 2;
const float TASKBAR_BUTTON_WIDTH = 60.0f;
const float TASKBAR_BUTTON_HEIGHT = 35.0f;
const float TASKBAR_BUTTON_Y = (TASKBAR_HEIGHT - TASKBAR_BUTTON_HEIGHT) / 2;

// This loads the image file and copies to the GPU as a texture
void Taskbar::addIcon(const char *name, const char *iconPath,
                      AWindow *window) {
  int width, height, channels;
  unsigned char *pixels = stbi_load(iconPath, &width, &height, &channels, 4);

  unsigned int texture = 0;
  if (pixels) {
    glGenTextures(1, &texture);
    glBindTexture(GL_TEXTURE_2D, texture);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
    glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA, width, height, 0, GL_RGBA,
                 GL_UNSIGNED_BYTE, pixels);
    stbi_image_free(pixels);
  } else {
    std::cout << "Could not load icon: " << iconPath << std::endl;
  }

  taskbarIcons.push_back({name, texture, window});
}

void Taskbar::unloadIcons() {
  for (auto &icon : taskbarIcons) {
    glDeleteTextures(1, &icon.texture);
  }
}

void Taskbar::draw() {
  ImVec2 screen = ImGui::GetIO().DisplaySize;

  // taskbar is a window pinned to the bottom of the screen
  ImGui::SetNextWindowPos(ImVec2(0, screen.y - TASKBAR_HEIGHT));
  ImGui::SetNextWindowSize(ImVec2(screen.x, TASKBAR_HEIGHT));
  ImGui::PushStyleVar(ImGuiStyleVar_WindowPadding, ImVec2(0, 0));
  ImGui::PushStyleVar(ImGuiStyleVar_WindowBorderSize, 0.0f);
  ImGui::PushStyleColor(ImGuiCol_WindowBg,
                        ImVec4(0.08f, 0.09f, 0.12f, 0.95f)); // dark
  ImGui::Begin("Taskbar", NULL,
               ImGuiWindowFlags_NoDecoration | ImGuiWindowFlags_NoMove);
  ImGui::PopStyleColor();
  ImGui::PopStyleVar(2);

  // App icons on the left
  ImVec2 iconSize(TASKBAR_ICON_SIZE, TASKBAR_ICON_SIZE);
  ImGui::SetCursorPos(ImVec2(TASKBAR_MARGIN, TASKBAR_ICON_Y));
  ImGui::PushStyleVar(ImGuiStyleVar_ItemSpacing, ImVec2(10, 0));
  ImGui::PushStyleVar(ImGuiStyleVar_FramePadding,
                      ImVec2(TASKBAR_ICON_PADDING, TASKBAR_ICON_PADDING));
  for (auto &icon : taskbarIcons) {
    // highlight the button while its window is open
    bool isOpen = icon.window->isShown();
    if (isOpen) {
      ImGui::PushStyleColor(ImGuiCol_Button,
                            ImVec4(0.2f, 0.4f, 0.7f, 1.0f)); // blue
      ImGui::PushStyleColor(ImGuiCol_ButtonHovered,
                            ImVec4(0.3f, 0.5f, 0.8f, 1.0f)); // lighter blue
    }
    bool clicked;
    if (icon.texture) {
      clicked = ImGui::ImageButton(icon.name.c_str(),
                                   (ImTextureID)icon.texture, iconSize);
    } else {
      // The image failed to load, so fall back to a text button
      clicked = ImGui::Button(
          icon.name.c_str(),
          ImVec2(iconSize.x + TASKBAR_ICON_PADDING * 2,
                 iconSize.y + TASKBAR_ICON_PADDING * 2));
    }
    if (clicked) {
      if (isOpen) {
        icon.window->hide();
      } else {
        icon.window->show();
      }
    }
    if (isOpen) {
      ImGui::PopStyleColor(2);
    }
    ImGui::SetItemTooltip("%s", icon.name.c_str());
    ImGui::SameLine();
  }
  ImGui::PopStyleVar(2);

  // System tray on the right
  drawSystemTray();

  ImGui::End();
}

void Taskbar::drawSystemTray() {
  // PWR button (moved here from the desktop)
  ImGui::SetCursorPos(
      ImVec2(ImGui::GetWindowWidth() - TASKBAR_BUTTON_WIDTH - TASKBAR_MARGIN,
             TASKBAR_BUTTON_Y));
  ImGui::PushStyleColor(ImGuiCol_Button, ImVec4(0.6f, 0.1f, 0.1f, 1.0f)); // red
  ImGui::PushStyleColor(ImGuiCol_ButtonHovered,
                        ImVec4(0.8f, 0.15f, 0.15f, 1.0f)); // lighter red
  if (ImGui::Button("PWR",
                    ImVec2(TASKBAR_BUTTON_WIDTH, TASKBAR_BUTTON_HEIGHT))) {
    powerButtonPressed = true;
  }
  ImGui::PopStyleColor(2);
  ImGui::SetItemTooltip("Shut down");
}
