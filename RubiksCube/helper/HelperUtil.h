#pragma once
#include <GL/glew.h>
#include <GLFW/glfw3.h>

class HelperUtil
{
  public:
    static void APIENTRY openGLDebugCallback(GLenum source, GLenum type, GLuint id, GLenum severity,
                                             [[maybe_unused]] GLsizei length, const GLchar *message,
                                             [[maybe_unused]] const void *userData);
};
