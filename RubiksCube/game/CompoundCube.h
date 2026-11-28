#pragma once
#include <GL/glew.h>
#include <glm/ext/quaternion_float.hpp>
#include <glm/glm.hpp>

#include "Cubie.h"

class CompoundCube
{
  public:
    void initialize();
    void update();
    void render();
    void clearResources();

  private:
    GLuint m_shaderProgram = 0;
    GLint m_modelMatrixLocation = 0;
    Cubie m_cubeData[3][3][3] = {};

    glm::vec3 m_translation{};
    glm::quat m_orientation{};
};
