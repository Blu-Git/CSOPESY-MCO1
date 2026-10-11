#include "FilesApp.h"

FilesApp::FilesApp() : AWindow("Files", ImVec2(180, 120), ImVec2(520, 320)) {}

void FilesApp::draw() {
  if (!beginWindow()) {
    return;
  }

  // uses dummy values
  struct FileEntry {
    const char *name;
    const char *type;
    const char *size;
  };
  static const FileEntry files[] = {
      {"Documents", "Folder", "--"},
      {"Downloads", "Folder", "--"},
      {"Pictures", "Folder", "--"},
      {"notes.txt", "Text file", "2 KB"},
      {"cultofthetree.docx", "Document", "148 KB"},
      {"orangepeel.jpg", "Image", "1.2 MB"},
      {"severedcircle2.cpp", "C++ source", "3 KB"},
  };
  int fileCount = sizeof(files) / sizeof(files[0]);

  // address path stuff
  ImGui::TextDisabled("Path:");
  ImGui::SameLine();
  ImGui::Text("C:/Users/Guest/Documents");
  ImGui::Separator();

  
  float footerHeight = ImGui::GetFrameHeightWithSpacing();
  if (ImGui::BeginTable("FileTable", 3,
                        ImGuiTableFlags_Resizable | ImGuiTableFlags_Borders |
                            ImGuiTableFlags_RowBg | ImGuiTableFlags_ScrollY,
                        ImVec2(0, -footerHeight))) {
    ImGui::TableSetupColumn("Name");
    ImGui::TableSetupColumn("Type");
    ImGui::TableSetupColumn("Size");
    ImGui::TableHeadersRow();

    for (int i = 0; i < fileCount; i++) {
      ImGui::TableNextRow();

      ImGui::TableNextColumn();
      if (ImGui::Selectable(files[i].name, selectedRow == i,
                            ImGuiSelectableFlags_SpanAllColumns)) {
        selectedRow = i;
      }

      ImGui::TableNextColumn();
      ImGui::Text("%s", files[i].type);

      ImGui::TableNextColumn();
      ImGui::Text("%s", files[i].size);
    }

    ImGui::EndTable();
  }

  // status bar
  if (selectedRow >= 0) {
    ImGui::Text("Selected: %s", files[selectedRow].name);
  } else {
    ImGui::Text("%d items", fileCount);
  }

  endWindow();
}
