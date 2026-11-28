#pragma once
#define GLFW_INCLUDE_NONE
#include <GLFW/glfw3.h>
#include <memory>

#include "CompoundCube.h"

class Game
{
  public:
    void initialize(GLFWwindow *window);
    void update(double deltaTime);
    void render(float aspectRatio);
    void clearResources();

  private:
    std::unique_ptr<CompoundCube> m_compoundCube = nullptr;
};
