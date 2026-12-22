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

    CubieRenderer m_compoundCube[3][3][3]{};
};
