#pragma once
#include <GLFW/glfw3.h>

class Game
{
  public:
    void initialize(GLFWwindow *window);
    void update(double timeDelta);
    void render(float aspectRatio);
    void clearResources();
};
