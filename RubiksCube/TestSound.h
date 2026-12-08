#pragma once
#include "GameInterface.h"
#include "InputSystem.h"

class TestSound : public GameInterface {
public:
  void Initialize(GLFWwindow *window) override;
  void Update(double deltaTime) override;

private:
  InputSystem m_input;
};
