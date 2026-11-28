#pragma once
#include <GL/glew.h>
#include <glm/ext/quaternion_float.hpp>
#include <glm/glm.hpp>

class Cubie
{
  public:
    void initialize();
    void update();
    void render();
    void clearResources();

  private:
    GLuint m_vbo = 0;
    GLuint m_vao = 0;
    GLint m_modelMatrixLocation = 0;
    GLint m_vertexCount = 0;

    glm::vec3 m_translation{};
    glm::quat m_orientation{};
};
