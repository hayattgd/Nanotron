#include "render/openglrender.h"

#include <cstdint>
#include <iostream>
#include <string>

#include "GLFW/glfw3.h"
#include <GL/gl.h>
#include <GL/glext.h>
#include <glad/gles2.h>

#include "chip.h"
#include "file.h"

namespace Nanotron::Render {
OpenGLRenderer::Shader::Shader(const std::string &vertexPath,
                               const std::string &fragmentPath) {
  std::string vertex = LoadTextFile(vertexPath);
  std::string fragment = LoadTextFile(fragmentPath);

  GLuint vert_shader = glCreateShader(GL_VERTEX_SHADER);
  const char *vert_cstr = vertex.c_str();
  glShaderSource(vert_shader, 1, &vert_cstr, nullptr);
  glCompileShader(vert_shader);

  GLuint frag_shader = glCreateShader(GL_FRAGMENT_SHADER);
  const char *frag_cstr = fragment.c_str();
  glShaderSource(frag_shader, 1, &frag_cstr, nullptr);
  glCompileShader(frag_shader);

  program = glCreateProgram();
  glAttachShader(program, vert_shader);
  glAttachShader(program, frag_shader);
  glLinkProgram(program);
  glDeleteShader(vert_shader);
  glDeleteShader(frag_shader);
}

OpenGLRenderer::Shader::~Shader() { glDeleteProgram(program); }

void OpenGLRenderer::Shader::Bind() { glUseProgram(program); }

void OpenGLRenderer::Shader::Unbind() { glUseProgram(0); }

void OpenGLRenderer::Shader::SetUniformTexture(const char *name,
                                               GLuint texture) {
  GLint location = glGetUniformLocation(program, name);
  glActiveTexture(GL_TEXTURE0);
  glBindTexture(GL_TEXTURE_2D, texture);
  glUniform1i(location, 0);
}

OpenGLRenderer::OpenGLRenderer() {
  if (!gladLoadGLES2((GLADloadfunc)glfwGetProcAddress)) {
    std::cerr << "Failed to load OpenGL ES2" << std::endl;
    exit(1);
    return;
  }

  glGenTextures(1, &screenTexture);
  glBindTexture(GL_TEXTURE_2D, screenTexture);
  glTexImage2D(GL_TEXTURE_2D, 0, GL_RGB, Chip::SCREEN_WIDTH,
               Chip::SCREEN_HEIGHT, 0, GL_RGB, GL_UNSIGNED_BYTE, nullptr);

  glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_NEAREST);
  glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_NEAREST);
  glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE);
  glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);

  glBindTexture(GL_TEXTURE_2D, 0);

  float verts[] = {-1, -1, 0, 0, 1, -1, 1, 0, 1, 1, 1, 1, -1, 1, 0, 1};

  unsigned int idx[] = {0, 1, 2, 2, 3, 0};

  glGenBuffers(1, &vbo);
  glBindBuffer(GL_ARRAY_BUFFER, vbo);
  glBufferData(GL_ARRAY_BUFFER, sizeof(verts), verts, GL_STATIC_DRAW);

  glGenBuffers(1, &ebo);
  glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, ebo);
  glBufferData(GL_ELEMENT_ARRAY_BUFFER, sizeof(idx), idx, GL_STATIC_DRAW);

  defaultShader = new Shader("res/default.vert", "res/default.frag");
}

OpenGLRenderer::~OpenGLRenderer() {
  glDeleteBuffers(1, &vbo);
  glDeleteBuffers(1, &ebo);
  delete defaultShader;
}

void OpenGLRenderer::Render(int width, int height, const uint8_t *mem) {
  glViewport(0, 0, width, height);
  glClearColor(0.0f, 0.0f, 0.0f, 1.0f);
  glClear(GL_COLOR_BUFFER_BIT);

  uint8_t framebuffer[Chip::VRAM_SIZE * 3];
  for (int i = 0; i < Chip::VRAM_SIZE; i++) {
    uint8_t palette_idx = mem[Chip::VRAM_ADDR + i];
    framebuffer[i * 3] = mem[Chip::PALETTE_ADDR + palette_idx];
    framebuffer[i * 3 + 1] = mem[Chip::PALETTE_ADDR + palette_idx + 1];
    framebuffer[i * 3 + 2] = mem[Chip::PALETTE_ADDR + palette_idx + 2];
  }

  glBindTexture(GL_TEXTURE_2D, screenTexture);
  glTexSubImage2D(GL_TEXTURE_2D, 0, 0, 0, Chip::SCREEN_WIDTH,
                  Chip::SCREEN_HEIGHT, GL_RGB, GL_UNSIGNED_BYTE, &framebuffer);

  glBindBuffer(GL_ARRAY_BUFFER, vbo);
  glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, ebo);

  glEnableVertexAttribArray(0);
  glVertexAttribPointer(0, 2, GL_FLOAT, GL_FALSE, 4 * sizeof(float), (void *)0);

  glEnableVertexAttribArray(1);
  glVertexAttribPointer(1, 2, GL_FLOAT, GL_FALSE, 4 * sizeof(float),
                        (void *)(2 * sizeof(float)));

  defaultShader->Bind();
  defaultShader->SetUniformTexture("uTex", screenTexture);
  glDrawArrays(GL_TRIANGLE_FAN, 0, 4);
  defaultShader->Unbind();
}
} // namespace Nanotron::Render
