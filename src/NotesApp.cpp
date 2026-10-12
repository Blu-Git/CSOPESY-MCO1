#include "NotesApp.h"
#include <cfloat>
#include <cstring>

NotesApp::NotesApp() : AWindow("Notes", ImVec2(100, 80), ImVec2(420, 300)) {}

void NotesApp::draw() {
  if (!beginWindow()) {
    return;
  }

  
  float footerHeight = ImGui::GetFrameHeightWithSpacing();
  ImGui::InputTextMultiline("##notes", text, sizeof(text),
                            ImVec2(-FLT_MIN, -footerHeight));

  // footer
  if (ImGui::Button("Clear")) {
    text[0] = '\0';
  }
  ImGui::SameLine();
  ImGui::Text("%d characters", (int)strlen(text));

  endWindow();
}
