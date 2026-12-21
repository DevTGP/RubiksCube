#pragma once

class Debug
{
public:
    static void APIENTRY OpenGLDebugCallback(GLenum source, GLenum type, GLuint id,
                                             GLenum severity, GLsizei length,
                                             const GLchar* message, const void* userData);
};
