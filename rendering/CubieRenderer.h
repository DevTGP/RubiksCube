#pragma once
#include <vector>
#define GLEW_STATIC
#include <GL/glew.h>
#include <glm/ext.hpp>

class CubieRenderer
{
public:
    CubieRenderer() = default;
    void Initialize();
    void Update(double deltaTime);
    void Render(glm::mat4& cubeRotation);
    void ClearResources();

    void SetPosition(int x, int y, int z, float multiplier);
    void CreateMesh();

    void UpdateAnimation(float value, bool isReverse);
    void UpdateMouseAnimation(float value, bool isReverse);

    glm::vec3 m_translation{0.0f};
    glm::vec3 m_translationStart{0.0f};
    glm::vec3 m_translationEnd{0.0f};
    glm::quat m_orientation{1.0f, 0.0f, 0.0f, 0.0f};
    glm::quat m_orientationStart{1.0f, 0.0f, 0.0f, 0.0f};
    glm::quat m_orientationEnd{1.0f, 0.0f, 0.0f, 0.0f};
    glm::quat m_orientationMid{1.0f, 0.0f, 0.0f, 0.0f};

    float translationVectorLength = 0.0f;
    glm::vec3 rotationPoint{0.0};

    bool isRotating = false;

    void CalculateRotationPoint();

private:
    void AddSidePosition(int sideType, int direction);
    void AddSideColor(int sideType, int direction);

    float m_offset = 0.5f;
    float m_multiplier = 1.0f;

    std::vector<glm::vec3> m_verticesPosition{};
    std::vector<glm::vec3> m_verticesColor{};


    GLuint m_shaderProgram = 0;
    GLuint m_arrayBufferObject = 0;
    GLuint m_vertexBufferObject[2]{0, 0};
    GLint m_transformLocation = 0;
};
