#pragma once
#define GLEW_STATIC
// ReSharper disable once CppUnusedIncludeDirective
#include <GL/glew.h>

#include <GLFW/glfw3.h>

#include "../game/Game.h"

class Application
{
  public:
    void initializeSystem();
    void runSystemLoop() const;
    void shutdownSystem() const;

  private:
    void initializeGLFW(int width, int height, const char *title);
    static void enableDebug();

    GLFWwindow *m_window = nullptr;
    std::unique_ptr<Game> m_game = nullptr;
};
