#pragma once
#include <map>
#include <memory>

#include "Application.h"
#include "rendering/CubieRenderer.h"
#include "sfx/Music.h"
#include "sfx/Sound.h"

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
    bool IsKeyPressed(int key);
    glm::vec3 GetRotationAxis(int index);
    std::pair<std::vector<std::tuple<int, int, int>>, std::vector<std::tuple<int, int, int>>> GetRotationMap(
        glm::vec3 rotation, int index);
    void LogicRotate(glm::vec3& rotation, int index);
    void Rotate(const std::vector<std::tuple<int, int, int>>& rot, const glm::vec3& rotation, int index);


    void GetPickingRay(const glm::mat4& transformationMatrix, glm::vec3& startingPoint,
                       glm::vec3& direction);
    void GetMousePosition(double& xPos, double& yPos);

    std::map<int, bool> m_keyStates{};
    GLuint m_matricesUbo = 0;
    bool reversed = false;
    bool wasReversed = false;
    bool middle = false;

    std::vector<glm::vec3> debugDirection{};
    std::vector<glm::vec3> debugColor{};

    glm::vec3 debugPositionVec{};
    glm::vec3 debugDirectionVec{};

    GLuint vao;
    GLuint vbo[2];
    GLint m_transformLocation = 0;
    GLuint m_shaderProgram = 0;

    // --

    std::vector<glm::vec3> debugLinesBase{};
    std::vector<glm::vec3> debugLines{};
    std::vector<glm::vec3> debugLinesColor{};

    GLuint vaoDebugLines;
    GLuint vboDebugLines[2];
    GLint m_transformLocationDebugLines = 0;
    GLuint m_shaderProgramDebugLines = 0;

    // --

    std::vector<glm::vec3> layers{};

    std::vector<glm::vec3> debugPointsBase{};
    std::vector<glm::vec3> debugPoints{};
    std::vector<glm::vec3> debugPointsColor{};

    GLuint vaoDebugPoints;
    GLuint vboDebugPoints[2];
    GLint m_transformLocationDebugPoints = 0;
    GLuint m_shaderProgramDebugPoints = 0;

    // --

    bool mouseLock = false;
    glm::vec2 lockedPosition{};
    glm::vec2 currentPosition{};
    glm::vec3 lockedAxis{};
    float lockDistance = 0.05f;
    bool rotationChosen = false;
    bool isCubeHit = false;
    bool lockAxis = false;


    glm::mat4 viewProjectionMatrix{};

    bool isRotating = false;
    double rotationTime = 0.0;

    const double rotationDuration = 0.3;

    double lastXPos, lastYPos;
    bool wasClicked = false;

    float m_multiplier = 1.1f;


    Music music{};
    Sound sound{};

    ALCdevice* m_audioDevice = nullptr;
    ALCcontext* m_audioContext = nullptr;

    float rotationSpeed = 75.0f;
    GLFWwindow* m_window = nullptr;

    std::shared_ptr<CubieRenderer> m_compoundCube[3][3][3]{};
    glm::mat4 m_cubeRotation{1.0f};
    glm::quat m_cameraOrientation{1.0f, 0.0f, 0.0f, 0.0f};
    glm::vec3 m_cameraTranslation{0.0f, 0.0f, 8.0f};
};
