#include "HelperUtil.h"

#include <iostream>

void __stdcall HelperUtil::openGLDebugCallback(const GLenum source, const GLenum type, const GLuint id,
                                               const GLenum severity, [[maybe_unused]] GLsizei length,
                                               const GLchar *message, [[maybe_unused]] const void *userData)
{
    if (severity == GL_DEBUG_SEVERITY_NOTIFICATION)
        return;

    std::cerr << "|''''''''''   OpenGL Debug Message   ''''''''''|\n";
    std::cerr << "| Message : " << message << "\n";
    std::cerr << "| Source  : " << source << "\n";
    std::cerr << "| Type    : " << type << "\n";
    std::cerr << "| ID      : " << id << "\n";
    std::cerr << "| Severity: " << severity << "\n";
    std::cerr << "|______________________________________________|\n";

    if (severity == GL_DEBUG_SEVERITY_HIGH)
        std::cerr << "Critical Bug Detected\n";
}
