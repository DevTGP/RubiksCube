#include "TestTextureCubie.h"
#include <GLFW/glfw3.h>
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/quaternion.hpp>
#include <windows.h>

void TestTextureCubie::Initialize(GLFWwindow *window) {
  m_cubieRenderer.Initialize();
  m_turningAngle = 0.0f;
  m_input.setWindow(window);
  m_input.ObserveKey(GLFW_KEY_SPACE);
}

void TestTextureCubie::ClearResources() { m_cubieRenderer.ClearResources(); }

void TestTextureCubie::Update(double deltaTime) {
  m_turningAngle += glm::radians(60.0f * static_cast<float>(deltaTime));
  m_input.Update();
  if (m_input.IsPressed(GLFW_KEY_SPACE)) {
    PlaySound(TEXT("cat.wav"), nullptr, SND_FILENAME | SND_ASYNC);
  }
}

void TestTextureCubie::Render(float aspectRatio) {
  glm::mat4 globalTransformation =
      glm::perspective(glm::radians(45.0f), aspectRatio, 0.1f, 100.0f) *
      glm::lookAt(glm::vec3(0.0f, 0.0f, -3.0f), glm::vec3(0.0f),
                  glm::vec3(0.0f, 1.0f, 0.0f)) *
      glm::rotate(glm::mat4(1.0f), m_turningAngle, glm::vec3(1.0f, 1.0f, 1.0f));
  m_cubieRenderer.Render(globalTransformation);
}