#pragma once
#define GLEW_STATIC
#include <GL/glew.h>
#include <GLFW/glfw3.h>


class Application
{
public:
    Application() = default;
    virtual ~Application() = default;

    void InitializeSystem();
    void RunCoreLoop();
    void ShutdownSystem();

protected:
    virtual void Initialize(GLFWwindow* window) = 0;
    virtual void Update(GLdouble deltaTime) = 0;
    virtual void Render(GLfloat aspectRatio) = 0;
    virtual void ClearResources() = 0;

private:
    GLFWwindow* m_window = nullptr;
};
