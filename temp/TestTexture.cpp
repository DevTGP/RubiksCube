#include "TestTexture.h"

#define STB_IMAGE_IMPLEMENTATION
#include <stb_image.h>
#include <glm/fwd.hpp>
#include <glm/ext/matrix_clip_space.hpp>
#include <glm/ext/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>

#include "ShaderUtil.h"


void TestTexture::Initialize()
{
    m_shaderProgram = ShaderUtil::CreateShaderProgram("VTexture.glsl", "FTexture.glsl");

    constexpr float positions[] = {
        0.0f, 1.0f, 0.0f,
        1.0f, -1.0f, 0.0f,
        -1.0f, -1.0f, 0.0f,
    };

    m_transformLocation = glGetUniformLocation(m_shaderProgram, "transformation");

    glGenVertexArrays(1, &m_arrayBufferObject);
    glGenBuffers(1, &m_vertexBufferObject);

    glBindVertexArray(m_arrayBufferObject);
    glBindBuffer(GL_ARRAY_BUFFER, m_vertexBufferObject);
    glBufferData(GL_ARRAY_BUFFER, sizeof(positions), positions, GL_STATIC_DRAW);
    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 3 * sizeof(float), static_cast<void*>(nullptr));
    glEnableVertexAttribArray(0);
    glBindVertexArray(0);
    glBindBuffer(GL_ARRAY_BUFFER, 0);
}

void TestTexture::Render(float aspectRatio)
{
    glUseProgram(m_shaderProgram);
    glBindVertexArray(m_arrayBufferObject);

    glm::mat4 globalTransformation =
        glm::perspective(glm::radians(45.0f), aspectRatio, 0.1f, 100.0f)
        * glm::lookAt(glm::vec3(0.0f, 0.0f, -3.0f), glm::vec3(0.0f), glm::vec3(0.0f, 1.0f, 0.0f));
    glUniformMatrix4fv(m_transformLocation, 1, GL_FALSE, glm::value_ptr(globalTransformation));
    glDrawArrays(GL_TRIANGLES, 0, 3);

    glBindVertexArray(0);
    glUseProgram(0);
}

void TestTexture::ClearResources()
{
    glDeleteProgram(m_shaderProgram);
    glDeleteBuffers(1, &m_vertexBufferObject);
    glDeleteVertexArrays(1, &m_arrayBufferObject);
}
