#include "TestSound.h"

#include <GLFW/glfw3.h>
#include <windows.h>

void TestSound::Initialize(GLFWwindow *window) {
  m_input.setWindow(window);

  m_input.ObserveKey(GLFW_KEY_SPACE);
}
void TestSound::Update(double deltaTime) {
  m_input.Update();
  if (m_input.IsPressed(GLFW_KEY_SPACE)) {
    PlaySound(TEXT("cat.wav"), nullptr, SND_FILENAME | SND_ASYNC);
  }
}