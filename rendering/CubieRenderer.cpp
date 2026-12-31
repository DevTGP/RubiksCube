#include "CubieRenderer.h"

#include <iostream>

#include "util/ShaderUtil.h"


void CubieRenderer::Initialize()
{
    m_shaderProgram = ShaderUtil::CreateShaderProgram("assets/shader/vertex/default.glsl",
                                                      "assets/shader/fragment/default.glsl");
    m_transformLocation = glGetUniformLocation(m_shaderProgram, "transformation");

    glGenVertexArrays(1, &m_arrayBufferObject);
    glGenBuffers(2, m_vertexBufferObject);

    glBindVertexArray(m_arrayBufferObject);

    glBindBuffer(GL_ARRAY_BUFFER, m_vertexBufferObject[0]);
    glBufferData(GL_ARRAY_BUFFER, sizeof(glm::vec3) * m_verticesPosition.size(), m_verticesPosition.data(),
                 GL_STATIC_DRAW);

    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 3 * sizeof(float), nullptr);
    glEnableVertexAttribArray(0);

    glBindBuffer(GL_ARRAY_BUFFER, m_vertexBufferObject[1]);
    glBufferData(GL_ARRAY_BUFFER, sizeof(glm::vec3) * m_verticesColor.size(), m_verticesColor.data(), GL_STATIC_DRAW);

    glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, 3 * sizeof(float), nullptr);
    glEnableVertexAttribArray(1);

    glBindVertexArray(0);
    glBindBuffer(GL_ARRAY_BUFFER, 0);
}


void CubieRenderer::Update([[maybe_unused]] double deltaTime) {}


void CubieRenderer::Render(glm::mat4& cubeRotation)
{
    glUseProgram(m_shaderProgram);
    glBindVertexArray(m_arrayBufferObject);

    glm::mat4 modelMatrix = glm::translate(glm::mat4(1.0f) * cubeRotation, m_translation * m_multiplier);
    modelMatrix *= glm::mat4_cast(m_orientation);

    glUniformMatrix4fv(m_transformLocation, 1, GL_FALSE, glm::value_ptr(modelMatrix));
    glDrawArrays(GL_TRIANGLES, 0, 6 * 6);

    glBindVertexArray(0);
    glUseProgram(0);
}


void CubieRenderer::ClearResources()
{
    glDeleteVertexArrays(1, &m_arrayBufferObject);
    glDeleteBuffers(2, m_vertexBufferObject);
    glDeleteProgram(m_shaderProgram);
}


void CubieRenderer::SetPosition(const int x, const int y, const int z, float multiplier)
{
    m_multiplier = multiplier;
    m_translation = glm::vec3(x, y, z);
    m_translationStart = m_translation;
    m_translationEnd = m_translation;
}


void CubieRenderer::CreateMesh()
{
    for (int sideType = 0; sideType < 3; ++sideType)
    {
        for (int direction : {-1, 1})
        {
            AddSidePosition(sideType, direction);
            AddSideColor(sideType, direction);
        }
    }
}

void CubieRenderer::UpdateAnimation(float value, bool isReverse)
{
    m_orientation = m_orientationStart + value * (m_orientationEnd - m_orientationStart);
    m_orientation = glm::normalize(m_orientation);
    // m_translation = m_translationStart + value * (m_translationEnd - m_translationStart);
    // m_translation = glm::normalize(m_translation - rotationPoint) * translationVectorLength + rotationPoint;
    m_translation = (m_translationStart - rotationPoint) * (glm::rotate(glm::quat{1.0f, 0.0f, 0.0f, 0.0f},
                                                                        glm::radians(isReverse ? -90.0f : 90.0f) *
                                                                        value,
                                                                        rotationPoint)) + rotationPoint;
}

void CubieRenderer::UpdateMouseAnimation(float value, bool isReverse)
{
    m_orientation = m_orientationEnd * m_orientationStart;
    m_orientation = glm::normalize(m_orientation);
    m_translation = (m_translationStart - rotationPoint) * (glm::rotate(glm::quat{1.0f, 0.0f, 0.0f, 0.0f},
                                                                        glm::radians(isReverse ? -90.0f : 90.0f) *
                                                                        value,
                                                                        rotationPoint)) + rotationPoint;
}


void CubieRenderer::CalculateRotationPoint()
{
    translationVectorLength = length(m_translationStart - rotationPoint);
}

void CubieRenderer::AddSidePosition(int sideType, int direction)
{
    assert(sideType >= 0 && sideType <= 2);
    glm::vec3 cornerPoints[2][2];

    const int localXDim = (sideType + 1) % 3;
    const int localYDim = (sideType + 2) % 3;

    for (const int i : {0, 1})
    {
        for (const int j : {0, 1})
        {
            glm::vec3 localPoint(static_cast<float>(direction) * m_offset);
            localPoint[localXDim] = ((2.0f * static_cast<float>(i) - 1.0f) * direction) * m_offset;
            localPoint[localYDim] = (2.0f * static_cast<float>(j) - 1.0f) * m_offset;
            cornerPoints[i][j] = localPoint;
        }
    }

    m_verticesPosition.push_back(cornerPoints[0][0]);
    m_verticesPosition.push_back(cornerPoints[1][0]);
    m_verticesPosition.push_back(cornerPoints[0][1]);

    m_verticesPosition.push_back(cornerPoints[1][0]);
    m_verticesPosition.push_back(cornerPoints[1][1]);
    m_verticesPosition.push_back(cornerPoints[0][1]);
}


void CubieRenderer::AddSideColor(int sideType, int direction)
{
    constexpr glm::vec3 c[7] = {
        glm::vec3{0.0f, 0.0f, 1.0f}, // blue
        glm::vec3{1.0f, 1.0f, 1.0f}, // white
        glm::vec3{1.0f, 0.5f, 0.0f}, // orange
        glm::vec3{0.0f, 1.0f, 0.0f}, // green
        glm::vec3{1.0f, 1.0f, 0.0f}, // yellow
        glm::vec3{1.0f, 0.0f, 0.0f}, // red
        glm::vec3{0.0f, 0.0f, 0.0f}, // black
    };
    int index = direction = direction == -1 ? 0 : 1;
    index *= 3;
    index += sideType;

    if (m_translation.x > -0.999f && index == 0)
        index = 6;
    if (m_translation.x < 0.999f && index == 3)
        index = 6;
    if (m_translation.y > -0.999f && index == 1)
        index = 6;
    if (m_translation.y < 0.999f && index == 4)
        index = 6;
    if (m_translation.z > -0.999f && index == 2)
        index = 6;
    if (m_translation.z < 0.999f && index == 5)
        index = 6;

    for (auto _ : {1, 2, 3, 4, 5, 6})
        m_verticesColor.push_back(c[index]);
}
