#pragma once

#include <string>

#include <GL/gl.h>

namespace Nanotron::Render {
class OpenGLRenderer {
public:
  class Shader {
  public:
    Shader(const std::string &vertexPath, const std::string &fragmentPath);
    ~Shader();

    void Bind();
    void Unbind();

    void SetUniformTexture(const char *name, GLuint texture);

  private:
    GLuint program;
  };

  OpenGLRenderer();
  ~OpenGLRenderer();

  void Render(int width, int height, const uint8_t *mem);

private:
  GLuint vbo;
  GLuint ebo;
  GLuint screenTexture;
  Shader *defaultShader;
};
} // namespace Nanotron::Render
