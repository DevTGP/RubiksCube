#pragma once
#include <vector>
#define GLEW_STATIC
#include <GL/glew.h>
#include <glm/ext.hpp>

class CubieRenderer
{
public:
    void Initialize();
    void Update(double deltaTime);
    void Render(const glm::mat4& transformationMatrix);
    void ClearResources();

private:
    std::vector<float> m_verticesPosition;
    std::vector<float> m_verticesColor;

    glm::vec3 m_translation{0.0f};
    glm::quat m_orientation{};

    GLuint m_shaderProgram = 0;
    GLuint m_arrayBufferObject = 0;
    GLuint m_vertexBufferObject[2]{0, 0};
    GLint m_transformLocation = 0;
};
