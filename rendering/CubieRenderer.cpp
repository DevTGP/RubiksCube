#include "CubieRenderer.h"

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


void CubieRenderer::Render(const glm::mat4& transformationMatrix)
{
    glUseProgram(m_shaderProgram);
    glBindVertexArray(m_arrayBufferObject);

    glUniformMatrix4fv(m_transformLocation, 1, GL_FALSE, glm::value_ptr(transformationMatrix));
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
