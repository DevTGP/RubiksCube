#pragma once
#include "CubieTextureRenderer.h"
#include "GameInterface.h"
#include "InputSystem.h"

class TestTextureCubie : public GameInterface {

public:
  void Initialize(GLFWwindow *window) override;
  void Update(double deltaTime) override;
  void Render(float aspectRatio) override;

  void ClearResources() override;

private:
  GLuint m_Shader_Program;
  CubieTextureRenderer m_cubieRenderer;
  float m_turningAngle;
  InputSystem m_input;
};
