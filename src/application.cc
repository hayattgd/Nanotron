#include "application.h"

#include <chrono>
#include <iostream>
#include <thread>

#include "GLFW/glfw3.h"
#include "glad/gles2.h"

#include "chip.h"
#include "file.h"
#include "render/openglrender.h"

namespace Nanotron {
Application::Application() {
  if (!glfwInit()) {
    std::cerr << "Failed to initialize GLFW" << std::endl;
    exit(1);
    return;
  }

  glfwWindowHint(GLFW_CLIENT_API, GLFW_OPENGL_ES_API);
  glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 2);
  glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 0);

  window = glfwCreateWindow(320, 180, "Nanotron", nullptr, nullptr);
  if (!window) {
    glfwTerminate();
    std::cerr << "Failed to create window" << std::endl;
    exit(1);
    return;
  }

  glfwMakeContextCurrent(window);

  chip = new Chip();
  render = new Render::OpenGLRenderer();

  chip->vfs->CreateFile("/system/boot.lua");
  std::string boot_script = LoadTextFile("res/boot.lua");
  chip->vfs->Write("/system/boot.lua", boot_script);
  chip->RunProgram(boot_script);
}

Application::~Application() {}

void Application::Update() {
  auto start = std::chrono::high_resolution_clock::now();
  frames++;

  int width, height;
  glfwGetWindowSize(window, &width, &height);

  chip->Update();
  render->Render(width, height, &chip->GetRAM());

  glfwSwapBuffers(window);
  glfwPollEvents();

  auto end = std::chrono::high_resolution_clock::now();
  std::chrono::duration<double> elapsed = end - start;
  double delay = FRAME_TIME - elapsed.count();
  if (delay > 0.0) {
    std::this_thread::sleep_for(std::chrono::duration<double>(delay));
  }
}

bool Application::IsRunning() { return !glfwWindowShouldClose(window); }

void Application::Exit() {
  delete chip;
  glfwDestroyWindow(window);
  glfwTerminate();
}

uint32_t Application::GetCurrentFrame() { return frames; }
} // namespace Nanotron
