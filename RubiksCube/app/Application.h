#pragma once
#define GLEW_STATIC
#include <GL/glew.h>
#include <GLFW/glfw3.h>

class Application
{
  public:
    void initializeSystem();
    void runSystemLoop();
    static void shutdownSystem();

  private:
    GLFWwindow *m_window = nullptr;
};
