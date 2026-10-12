#include "AWindow.h"

bool AWindow::beginWindow() {
  if (!isVisible) {
    return false;
  }

  // are only run the first time that the window is shown
  ImGui::SetNextWindowPos(defaultPos, ImGuiCond_FirstUseEver);
  ImGui::SetNextWindowSize(defaultSize, ImGuiCond_FirstUseEver);

  // 'X' button sets isVisible to false
  if (!ImGui::Begin(windowName.c_str(), &isVisible)) {
    // Collapsed windows still need a matching End()
    ImGui::End();
    return false;
  }
  return true;
}

void AWindow::endWindow() { ImGui::End(); }
