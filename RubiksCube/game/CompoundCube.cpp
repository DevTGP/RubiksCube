#include "CompoundCube.h"

#include "../helper/ShaderUtil.h"

void CompoundCube::initialize()
{
    m_shaderProgram = ShaderUtil::createShaderProgram("assets/vertex/VCubie.glsl", "assets/fragment/FCubie.glsl");
    m_modelMatrixLocation = glGetUniformLocation(m_shaderProgram, "modelMatrix");

    for (const int X : {0, 1, 2})
        for (const int Y : {0, 1, 2})
            for (const int Z : {0, 1, 2})
                m_cubeData[X][Y][Z] = Cubie{};
}

void CompoundCube::update()
{
    m_translation = glm::vec3{};
}
void CompoundCube::render()
{
    glUseProgram(m_shaderProgram);

    for (const int X : {0, 1, 2})
        for (const int Y : {0, 1, 2})
            for (const int Z : {0, 1, 2})
                m_cubeData[X][Y][Z].render();

    glUseProgram(0);
}
void CompoundCube::clearResources()
{
    for (const int X : {0, 1, 2})
        for (const int Y : {0, 1, 2})
            for (const int Z : {0, 1, 2})
                m_cubeData[X][Y][Z].clearResources();
    glDeleteProgram(m_shaderProgram);
}
