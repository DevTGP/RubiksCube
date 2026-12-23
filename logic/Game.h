#pragma once
#include "Application.h"
#include "rendering/CubieRenderer.h"

class Game : public Application
{
public:
    explicit Game();
    ~Game() override = default;

protected:
    void Initialize(GLFWwindow* window) override;
    void Update(GLdouble deltaTime) override;
    void Render(GLfloat aspectRatio) override;
    void ClearResources() override;
    void UpdateGlobalMatrix(float aspectRatio);

    GLuint m_matricesUbo = 0;

    float rotationSpeed = 30.0f;
    GLFWwindow* m_window = nullptr;

    CubieRenderer m_compoundCube[3][3][3]{};
    glm::mat4 m_cubeRotation{1.0f};
    glm::quat m_cameraOrientation{1.0f, -0.15f, 0.15f, 0.0f};
    glm::vec3 m_cameraTranslation{3.0f, 3.0f, 8.0f};
};
