#include "TaskManager.h"

TaskManager::TaskManager() : AWindow("Task Manager", ImVec2(180, 120), ImVec2(540, 340)) {}

void TaskManager::draw() {
    if (!beginWindow()) {
        return;
    }

    struct ProcessEntry {
        const char *name;
        const char *status;
        const char *cpu;
        const char *memory;
        const char *disk;
        const char *network;
    };

    static const ProcessEntry processes[] = {
        {"systemd",           "Running", "0.1%", "12.4 MB",  "0.0 MB/s", "0.0 KB/s"},
        {"kthreadd",          "Running", "0.0%",  "0.0 MB",  "0.0 MB/s", "0.0 KB/s"},
        {"rcu_sched",        "Running", "0.2%",  "0.0 MB",  "0.0 MB/s", "0.0 KB/s"},
        {"sshd",              "Running", "0.0%",   "4.2 MB", "0.0 MB/s", "0.1 KB/s"},
        {"dockerd",           "Running", "1.2%", "85.6 MB",  "0.1 MB/s", "2.4 KB/s"},
        {"containerd",        "Running", "0.5%", "42.1 MB",  "0.0 MB/s", "0.0 KB/s"},
        {"nginx",             "Running", "0.8%", "18.3 MB",  "0.0 MB/s", "15.2 KB/s"},
        {"mysqld",            "Running", "3.4%", "412.0 MB", "1.2 MB/s", "8.1 KB/s"},
        {"redis-server",      "Running", "0.4%", "35.8 MB",  "0.0 MB/s", "1.1 KB/s"},
        {"postgres",          "Running", "1.1%", "128.5 MB", "0.4 MB/s", "3.5 KB/s"},
        {"node",              "Running", "4.8%", "210.3 MB", "0.0 MB/s", "0.5 KB/s"},
        {"python3",           "Running", "12.5%","340.1 MB", "2.1 MB/s", "0.0 KB/s"},
        {"java",              "Running", "8.3%", "850.4 MB", "0.5 MB/s", "1.2 KB/s"},
        {"code",              "Running", "6.2%", "512.9 MB", "0.3 MB/s", "0.0 KB/s"},
        {"chrome",            "Running", "15.4%","1240.5 MB","4.5 MB/s", "120.4 KB/s"},
        {"firefox",           "Running", "9.1%", "980.2 MB", "1.1 MB/s", "45.8 KB/s"},
        {"bash",              "Sleeping","0.0%",   "3.1 MB", "0.0 MB/s", "0.0 KB/s"},
        {"zsh",               "Sleeping","0.0%",   "4.8 MB", "0.0 MB/s", "0.0 KB/s"},
        {"htop",              "Running", "1.5%",   "5.6 MB", "0.0 MB/s", "0.0 KB/s"},
        {"cron",              "Sleeping","0.0%",   "2.1 MB", "0.0 MB/s", "0.0 KB/s"},
        {"rsyslogd",          "Running", "0.1%",   "8.2 MB", "0.2 MB/s", "0.0 KB/s"},
        {"dbus-daemon",       "Running", "0.0%",   "4.0 MB", "0.0 MB/s", "0.0 KB/s"},
        {"udevd",             "Running", "0.0%",   "3.5 MB", "0.0 MB/s", "0.0 KB/s"},
        {"networkd",          "Running", "0.1%",   "6.1 MB", "0.0 MB/s", "0.2 KB/s"},
        {"resolved",          "Running", "0.1%",   "9.4 MB", "0.0 MB/s", "0.8 KB/s"},
        {"pulseaudio",        "Running", "1.0%",  "24.5 MB", "0.0 MB/s", "0.0 KB/s"},
        {"xorg",              "Running", "2.3%", "156.8 MB", "0.0 MB/s", "0.0 KB/s"},
        {"gnome-shell",       "Running", "5.1%", "420.7 MB", "0.1 MB/s", "0.0 KB/s"},
        {"tmux",              "Sleeping","0.0%",   "7.3 MB", "0.0 MB/s", "0.0 KB/s"},
        {"git",               "Sleeping","0.0%",  "11.2 MB", "0.0 MB/s", "0.0 KB/s"}
    };

    int processCount = sizeof(processes) / sizeof(processes[0]);

    ImGui::Text("Processes");
    ImGui::Separator();

    float footerHeight = ImGui::GetFrameHeightWithSpacing();

    if (ImGui::BeginTable("ProcessTable", 6, 
                            ImGuiTableFlags_Resizable | ImGuiTableFlags_Borders |
                            ImGuiTableFlags_RowBg | ImGuiTableFlags_ScrollY,
                            ImVec2(0, -footerHeight))) {
        ImGui::TableSetupColumn("Name");
        ImGui::TableSetupColumn("Status");
        ImGui::TableSetupColumn("CPU");
        ImGui::TableSetupColumn("Memory");
        ImGui::TableSetupColumn("Disk");
        ImGui::TableSetupColumn("Network");
        ImGui::TableHeadersRow();

        for (int i = 0; i < processCount; i++) {
            ImGui::TableNextRow();
            ImGui::TableNextColumn();

            if (ImGui::Selectable(processes[i].name, selectedRow == i, 
                                    ImGuiSelectableFlags_SpanAllColumns)) {
                selectedRow = i;
            }

            ImGui::TableNextColumn();
            ImGui::Text("%s", processes[i].status);
            ImGui::TableNextColumn();
            ImGui::Text("%s", processes[i].cpu);
            ImGui::TableNextColumn();
            ImGui::Text("%s", processes[i].memory);
            ImGui::TableNextColumn();
            ImGui::Text("%s", processes[i].disk);
            ImGui::TableNextColumn();
            ImGui::Text("%s", processes[i].network);
        }

        ImGui::EndTable();
    }

    endWindow();
}