#pragma once
#include <GL/glew.h>
#include <GLFW/glfw3.h>


class Debug
{
public:
    static void APIENTRY OpenGLDebugCallback(GLenum source, GLenum type, GLuint id,
                                             GLenum severity, GLsizei length,
                                             const GLchar* message, const void* userData);
};
