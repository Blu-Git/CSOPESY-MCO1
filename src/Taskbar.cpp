#include "Taskbar.h"

// NOTE: FEEL FREE TO MODIFY THESE
const float TASKBAR_HEIGHT = 50.0f;
const float TASKBAR_MARGIN = 15.0f;
const float TASKBAR_BUTTON_WIDTH = 60.0f;
const float TASKBAR_BUTTON_HEIGHT = 35.0f;
const float TASKBAR_BUTTON_Y = (TASKBAR_HEIGHT - TASKBAR_BUTTON_HEIGHT) / 2;

void Taskbar::addIcon(const char *label, const char *name, AWindow *window) {
  taskbarIcons.push_back({label, name, window});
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

  // app buttons on the left
  ImGui::SetCursorPos(ImVec2(TASKBAR_MARGIN, TASKBAR_BUTTON_Y));
  ImGui::PushStyleVar(ImGuiStyleVar_ItemSpacing, ImVec2(10, 0));
  for (auto &icon : taskbarIcons) {
    // highlight the button while its window is open
    bool isOpen = icon.window->isShown();
    if (isOpen) {
      ImGui::PushStyleColor(ImGuiCol_Button,
                            ImVec4(0.2f, 0.4f, 0.7f, 1.0f)); // blue
      ImGui::PushStyleColor(ImGuiCol_ButtonHovered,
                            ImVec4(0.3f, 0.5f, 0.8f, 1.0f)); // lighter blue
    }
    if (ImGui::Button(icon.label.c_str(),
                      ImVec2(TASKBAR_BUTTON_WIDTH, TASKBAR_BUTTON_HEIGHT))) {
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
  ImGui::PopStyleVar();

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
