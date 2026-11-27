#pragma once
#define GLEW_STATIC
#include <GL/glew.h>

#include <GLFW/glfw3.h>

class Application
{
  public:
    void initializeSystem();
    void runSystemLoop() const;
    static void shutdownSystem();

  private:
    void initializeGLFW(int width, int height, const char *title);
    static void enableDebug();

    GLFWwindow *m_window = nullptr;
};
