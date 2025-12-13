#pragma once

#include <cstdint>

#include "GLFW/glfw3.h"
#include <GL/gl.h>

#include "chip.h"
#include "render/openglrender.h"

namespace Nanotron {
class Application {
public:
  static constexpr double TARGET_FPS = 60.0;
  static constexpr double FRAME_TIME = 1.0 / TARGET_FPS;
  Application();
  ~Application();
  void Update();
  bool IsRunning();
  void Exit();
  uint32_t GetCurrentFrame();

private:
  uint32_t frames;
  GLFWwindow *window;
  Chip *chip;
  Render::OpenGLRenderer *render;
};
} // namespace Nanotron
