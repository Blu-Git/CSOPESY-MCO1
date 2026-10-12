#include "Desktop.h"
#include "FilesApp.h"
#include "NotesApp.h"
#include "TaskManager.h"
#include "Taskbar.h"
#include "imgui.h"
#include "imgui_impl_glfw.h"
#include "imgui_impl_opengl3.h"
#include <GLFW/glfw3.h>
#include <iostream>

// NOTE: FEEL FREE TO MODIFY THESE
const int WINDOW_WIDTH = 1280;
const int WINDOW_HEIGHT = 720;
const char *WINDOW_TITLE = "CSOPESY Desktop OS Emulator";
const char *WALLPAPER_PATH = "assets/wallpaper.jpg";
const char *NOTES_ICON_PATH = "assets/notepad.png";
const char *FILES_ICON_PATH = "assets/file_explorer.png";
const char *TASKMANAGER_ICON_PATH = "assets/monitor.png"; // Computer icons created by xnimrodx - Flaticon. Link: https://www.flaticon.com/free-icons/computer

int main() {
  std::cout << "Starting..." << std::endl;

  // Bootstrapping and create the window
  glfwInit();
  glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
  glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
  glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);
  GLFWwindow *window =
      glfwCreateWindow(WINDOW_WIDTH, WINDOW_HEIGHT, WINDOW_TITLE, NULL, NULL);
  glfwMakeContextCurrent(window);
  glfwSwapInterval(1);

  // Start ImGui
  ImGui::CreateContext();
  ImGui_ImplGlfw_InitForOpenGL(window, true);
  ImGui_ImplOpenGL3_Init("#version 330");

  // System services go here
  Desktop desktop;
  desktop.loadWallpaper(WALLPAPER_PATH);
  NotesApp notesApp;
  FilesApp filesApp;
  TaskManager taskManager;
  Taskbar taskbar;
  taskbar.addIcon("Notes", NOTES_ICON_PATH, &notesApp);
  taskbar.addIcon("Files", FILES_ICON_PATH, &filesApp);
  taskbar.addIcon("TskMngr", TASKMANAGER_ICON_PATH, &taskManager);
  // TODO:: ADD EVERYTHING ELSE HERE

  // Main loop: runs until PWR is clicked
  while (!taskbar.powerButtonPressed) {
    glfwPollEvents();
    // NOTE: This ignores the "X" and only use the PWR button
    glfwSetWindowShouldClose(window, GLFW_FALSE);

    ImGui_ImplOpenGL3_NewFrame();
    ImGui_ImplGlfw_NewFrame();
    ImGui::NewFrame();

    // TODO: OTHER DRAWS GO HERE
    desktop.draw();
    notesApp.draw();
    filesApp.draw();
    taskManager.draw();
    taskbar.draw();

    ImGui::Render();
    int width, height;
    glfwGetFramebufferSize(window, &width, &height);
    glViewport(0, 0, width, height);
    glClear(GL_COLOR_BUFFER_BIT);
    ImGui_ImplOpenGL3_RenderDrawData(ImGui::GetDrawData());
    glfwSwapBuffers(window);
  }

  // CLEANUP FOR SHUTDOWN
  std::cout << "Shutting down..." << std::endl;
  desktop.unloadWallpaper();
  taskbar.unloadIcons();
  ImGui_ImplOpenGL3_Shutdown();
  ImGui_ImplGlfw_Shutdown();
  ImGui::DestroyContext();
  glfwDestroyWindow(window);
  glfwTerminate();
  return 0;
}
