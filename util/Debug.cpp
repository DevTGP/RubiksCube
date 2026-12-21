#include "Debug.h"

#include <iostream>


void APIENTRY Debug::OpenGLDebugCallback(GLenum source, GLenum type, GLuint id,
                                         GLenum severity, GLsizei length,
                                         const GLchar* message, const void* userData)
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
