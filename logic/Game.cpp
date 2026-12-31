#include "Game.h"

#include <iostream>
#include <variant>

#include "util/ShaderUtil.h"


Game::Game() : Application() {}


void Game::Initialize(GLFWwindow* window)
{
    // debugDirection
    m_shaderProgram = ShaderUtil::CreateShaderProgram("assets/shader/vertex/default.glsl",
                                                      "assets/shader/fragment/default.glsl");
    m_transformLocation = glGetUniformLocation(m_shaderProgram, "transformation");


    for (int _ : {0, 1})
    {
        debugDirection.push_back(glm::vec3{0.0f, 0.0f, 0.0f});
        debugColor.push_back(glm::vec3{1.0f, 0.0f, 0.0f});
    }
    glGenVertexArrays(1, &vao);
    glGenBuffers(2, vbo);

    glBindVertexArray(vao);

    glBindBuffer(GL_ARRAY_BUFFER, vbo[0]);
    glBufferData(GL_ARRAY_BUFFER, sizeof(glm::vec3) * debugDirection.size(), debugDirection.data(),
                 GL_DYNAMIC_DRAW);

    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 3 * sizeof(float), nullptr);
    glEnableVertexAttribArray(0);

    glBindBuffer(GL_ARRAY_BUFFER, vbo[1]);
    glBufferData(GL_ARRAY_BUFFER, sizeof(glm::vec3) * debugColor.size(), debugColor.data(), GL_DYNAMIC_DRAW);

    glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, 3 * sizeof(float), nullptr);
    glEnableVertexAttribArray(1);

    glBindVertexArray(0);
    glBindBuffer(GL_ARRAY_BUFFER, 0);

    // debugLines
    m_shaderProgramDebugLines = ShaderUtil::CreateShaderProgram("assets/shader/vertex/default.glsl",
                                                                "assets/shader/fragment/default.glsl");
    m_transformLocationDebugLines = glGetUniformLocation(m_shaderProgramDebugLines, "transformation");


    for (int i : {0, 1, 2})
    {
        for (int x : {-1, 1})
        {
            for (int y : {-1, 1})
            {
                glm::vec3 a{static_cast<float>(x) * 1.5f, static_cast<float>(y) * 1.5f, -3.0f};
                glm::vec3 b{static_cast<float>(x) * 1.5f, static_cast<float>(y) * 1.5f, 3.0f};

                glm::vec3 rot{0.0f};
                rot[i] = 1.0f;

                a = glm::rotate(glm::mat4{1.0f}, glm::radians(90.0f), rot) * glm::vec4{a, 0.0f};
                b = glm::rotate(glm::mat4{1.0f}, glm::radians(90.0f), rot) * glm::vec4{b, 0.0f};

                debugLinesBase.push_back(a * 2.0f / 3.0f * m_multiplier + a / 3.0f);
                debugLinesBase.push_back(b * 2.0f / 3.0f * m_multiplier + b / 3.0f);

                debugLines.push_back(a);
                debugLines.push_back(b);

                debugLinesColor.push_back(glm::vec3{0.0f, 0.0f, 1.0f});
                debugLinesColor.push_back(glm::vec3{0.0f, 0.0f, 1.0f});
            }
        }
    }

    // --
    for (int i : {0, 2, 1})
    {
        for (int x : {-1, 1})
        {
            glm::vec3 a{static_cast<float>(x) * 1.5f, 5.0f, 5.0f};

            glm::vec3 rot{0.0f};
            rot[i] = 1.0f;

            a = glm::rotate(glm::mat4{1.0f}, glm::radians(90.0f), rot) * glm::vec4{a, 0.0f};

            layers.push_back(a * 2.0f / 3.0f * m_multiplier + a / 3.0f);
        }
    }

    // --


    // --

    glGenVertexArrays(1, &vaoDebugLines);
    glGenBuffers(2, vboDebugLines);

    glBindVertexArray(vaoDebugLines);

    glBindBuffer(GL_ARRAY_BUFFER, vboDebugLines[0]);
    glBufferData(GL_ARRAY_BUFFER, sizeof(glm::vec3) * debugLines.size(), debugLines.data(),
                 GL_DYNAMIC_DRAW);

    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 3 * sizeof(float), nullptr);
    glEnableVertexAttribArray(0);

    glBindBuffer(GL_ARRAY_BUFFER, vboDebugLines[1]);
    glBufferData(GL_ARRAY_BUFFER, sizeof(glm::vec3) * debugLinesColor.size(), debugLinesColor.data(), GL_DYNAMIC_DRAW);

    glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, 3 * sizeof(float), nullptr);
    glEnableVertexAttribArray(1);

    glBindVertexArray(0);
    glBindBuffer(GL_ARRAY_BUFFER, 0);

    // debugPoints

    m_shaderProgramDebugPoints = ShaderUtil::CreateShaderProgram("assets/shader/vertex/default.glsl",
                                                                 "assets/shader/fragment/default.glsl");
    m_transformLocationDebugPoints = glGetUniformLocation(m_shaderProgramDebugPoints, "transformation");


    for (int _ : {0, 1, 2, 3, 4, 5})
    {
        glm::vec3 a{1.8f};
        debugPointsBase.push_back(a);
        debugPoints.push_back(a);
        debugPointsColor.push_back(glm::vec3{1.0f, 0.0f, 1.0f});
    }

    glGenVertexArrays(1, &vaoDebugPoints);
    glGenBuffers(2, vboDebugPoints);

    glBindVertexArray(vaoDebugPoints);

    glBindBuffer(GL_ARRAY_BUFFER, vboDebugPoints[0]);
    glBufferData(GL_ARRAY_BUFFER, sizeof(glm::vec3) * debugPoints.size(), debugPoints.data(),
                 GL_DYNAMIC_DRAW);

    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 3 * sizeof(float), nullptr);
    glEnableVertexAttribArray(0);

    glBindBuffer(GL_ARRAY_BUFFER, vboDebugPoints[1]);
    glBufferData(GL_ARRAY_BUFFER, sizeof(glm::vec3) * debugPointsColor.size(), debugPointsColor.data(),
                 GL_DYNAMIC_DRAW);

    glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, 3 * sizeof(float), nullptr);
    glEnableVertexAttribArray(1);

    glBindVertexArray(0);
    glBindBuffer(GL_ARRAY_BUFFER, 0);

    // --

    m_window = window;
    constexpr GLuint MATRICES_BINDING = 0;

    glGenBuffers(1, &m_matricesUbo);
    glBindBuffer(GL_UNIFORM_BUFFER, m_matricesUbo);
    glBufferData(GL_UNIFORM_BUFFER, 3 * sizeof(glm::mat4), nullptr, GL_DYNAMIC_DRAW);
    glBindBufferBase(GL_UNIFORM_BUFFER, MATRICES_BINDING, m_matricesUbo);
    glBindBuffer(GL_UNIFORM_BUFFER, 0);


    for (int x : {0, 1, 2})
    {
        for (int y : {0, 1, 2})
        {
            for (int z : {0, 1, 2})
            {
                m_compoundCube[x][y][z] = std::make_shared<CubieRenderer>();
                m_compoundCube[x][y][z]->SetPosition(x - 1, y - 1, z - 1, m_multiplier);
                m_compoundCube[x][y][z]->CreateMesh();
                m_compoundCube[x][y][z]->Initialize();
            }
        }
    }
    m_audioDevice = alcOpenDevice(nullptr);
    if (m_audioDevice == nullptr)
    {
        std::cerr << "No audio device found\n";
        return;
    }

    m_audioContext = alcCreateContext(m_audioDevice, nullptr);
    if (m_audioContext == nullptr)
    {
        SoundInterface::GetAlcError(m_audioDevice);
        return;
    }

    if (alcMakeContextCurrent(m_audioContext) == ALC_FALSE)
    {
        SoundInterface::GetAlcError(m_audioDevice);
        return;
    }

    music.Initialize(m_window);
    sound.Initialize(m_window);
}


glm::vec3 Game::GetRotationAxis(int index)
{
    glm::vec3 front{0.0f, 0.0f, 1.0f};
    glm::vec3 right{1.0f, 0.0f, 0.0f};
    glm::vec3 up{0.0f, 1.0f, 0.0f};

    glm::vec3 FRONT = m_cubeRotation * glm::vec4(front, 0.0f);
    glm::vec3 RIGHT = m_cubeRotation * glm::vec4(right, 0.0f);
    glm::vec3 UP = m_cubeRotation * glm::vec4(up, 0.0f);

    if (index == 0)
    {
        if (abs(RIGHT.x) > abs(FRONT.x) && abs(RIGHT.x) > abs(UP.x))
            return RIGHT.x > 0 ? right : -right;
        if (abs(FRONT.x) > abs(RIGHT.x) && abs(FRONT.x) > abs(UP.x))
            return FRONT.x > 0 ? front : -front;
        if (abs(UP.x) > abs(FRONT.x) && abs(UP.x) > abs(RIGHT.x))
            return UP.x > 0 ? up : -up;
    }

    if (index == 1)
    {
        if (abs(RIGHT.y) > abs(FRONT.y) && abs(RIGHT.y) > abs(UP.y))
            return RIGHT.y > 0 ? right : -right;
        if (abs(FRONT.y) > abs(RIGHT.y) && abs(FRONT.y) > abs(UP.y))
            return FRONT.y > 0 ? front : -front;
        if (abs(UP.y) > abs(FRONT.y) && abs(UP.y) > abs(RIGHT.y))
            return UP.y > 0 ? up : -up;
    }

    if (index == 2)
    {
        if (abs(RIGHT.z) > abs(FRONT.z) && abs(RIGHT.z) > abs(UP.z))
            return RIGHT.z > 0 ? right : -right;
        if (abs(FRONT.z) > abs(RIGHT.z) && abs(FRONT.z) > abs(UP.z))
            return FRONT.z > 0 ? front : -front;
        if (abs(UP.z) > abs(FRONT.z) && abs(UP.z) > abs(RIGHT.z))
            return UP.z > 0 ? up : -up;
    }
    return glm::vec3{0.0f};
}

void Game::GetPickingRay(const glm::mat4& transformationMatrix, glm::vec3& startingPoint,
                         glm::vec3& direction)
{
    double xClip, yClip;
    GetMousePosition(xClip, yClip);

    auto nearPoint = glm::vec4(static_cast<float>(xClip), static_cast<float>(yClip), -0.999f, 1.0f);
    auto farPoint = nearPoint;
    farPoint.z *= -1.0f;

    glm::mat4 inverse = glm::inverse(transformationMatrix);

    nearPoint = inverse * nearPoint;
    farPoint = inverse * farPoint;

    nearPoint = nearPoint / nearPoint.w;
    farPoint = farPoint / farPoint.w;

    startingPoint = nearPoint;
    direction = farPoint - nearPoint;

    direction = glm::normalize(direction);
}

void Game::GetMousePosition(double& xPos, double& yPos)
{
    glfwGetCursorPos(m_window, &xPos, &yPos);

    int windowX, windowY;
    glfwGetFramebufferSize(m_window, &windowX, &windowY);

    double xClipPos, yClipPos;
    xClipPos = (xPos / static_cast<double>(windowX - 1) - 0.5) * 2.0;
    yClipPos = -(yPos / static_cast<double>(windowY - 1) - 0.5) * 2.0;

    // std::cout << "ScreenCoordinates : (" << xPos << ", " << yPos << ")\n";
    // std::cout << "ClipCoordinates   : (" << xClipPos << ", " << yClipPos << ")\n";

    xPos = xClipPos;
    yPos = yClipPos;
}

void Game::Update(GLdouble deltaTime)
{
    sound.Update(deltaTime);
    music.Update(deltaTime);
    if (glfwGetKey(m_window, GLFW_KEY_A) == GLFW_PRESS)
    {
        m_cubeRotation = glm::mat4_cast(glm::rotate(glm::quat{1.0f, 0.0f, 0.0f, 0.f},
                                                    glm::radians(rotationSpeed) * static_cast<float>(deltaTime),
                                                    glm::vec3(0.0f, 1.0f, 0.0f))) * m_cubeRotation;
    }
    if (glfwGetKey(m_window, GLFW_KEY_D) == GLFW_PRESS)
    {
        m_cubeRotation = glm::mat4_cast(glm::rotate(glm::quat{1.0f, 0.0f, 0.0f, 0.f},
                                                    -glm::radians(rotationSpeed) * static_cast<float>(deltaTime),
                                                    glm::vec3(0.0f, 1.0f, 0.0f))) * m_cubeRotation;
    }
    if (glfwGetKey(m_window, GLFW_KEY_W) == GLFW_PRESS)
    {
        m_cubeRotation = glm::mat4_cast(glm::rotate(glm::quat{1.0f, 0.0f, 0.0f, 0.f},
                                                    glm::radians(rotationSpeed) * static_cast<float>(deltaTime),
                                                    glm::vec3(1.0f, 0.0f, 0.0f))) * m_cubeRotation;
    }
    if (glfwGetKey(m_window, GLFW_KEY_S) == GLFW_PRESS)
    {
        m_cubeRotation = glm::mat4_cast(glm::rotate(glm::quat{1.0f, 0.0f, 0.0f, 0.f},
                                                    -glm::radians(rotationSpeed) * static_cast<float>(deltaTime),
                                                    glm::vec3(1.0f, 0.0f, 0.0f))) * m_cubeRotation;
    }
    if (glfwGetKey(m_window, GLFW_KEY_Q) == GLFW_PRESS)
    {
        m_cubeRotation = glm::mat4_cast(glm::rotate(glm::quat{1.0f, 0.0f, 0.0f, 0.f},
                                                    glm::radians(rotationSpeed) * static_cast<float>(deltaTime),
                                                    glm::vec3(0.0f, 0.0f, 1.0f))) * m_cubeRotation;
    }
    if (glfwGetKey(m_window, GLFW_KEY_E) == GLFW_PRESS)
    {
        m_cubeRotation = glm::mat4_cast(glm::rotate(glm::quat{1.0f, 0.0f, 0.0f, 0.f},
                                                    -glm::radians(rotationSpeed) * static_cast<float>(deltaTime),
                                                    glm::vec3(0.0f, 0.0f, 1.0f))) * m_cubeRotation;
    }

    if (!mouseLock)
    {
        if (glfwGetMouseButton(m_window,GLFW_MOUSE_BUTTON_1) == GLFW_PRESS)
        {
            GetPickingRay(viewProjectionMatrix, debugPositionVec, debugDirectionVec);
            debugPositionVec = glm::inverse(m_cubeRotation) * glm::vec4{debugPositionVec, 1.0f};
            debugDirectionVec = glm::normalize(glm::inverse(m_cubeRotation) * glm::vec4{debugDirectionVec, 1.0f});
            debugDirectionVec = debugPositionVec + 20.0f * debugDirectionVec;

            // std::cout << debugPositionVec.x << ", " << debugPositionVec.y << ", " << debugPositionVec.z << std::endl;
            // std::cout << debugDirectionVec.x << ", " << debugDirectionVec.y << ", " << debugDirectionVec.z << "\n" <<
            // std::endl;
        }
    }
    debugDirection[0] = m_cubeRotation * glm::vec4{debugPositionVec, 0.0f};
    debugDirection[1] = m_cubeRotation * glm::vec4{debugDirectionVec, 0.0f};

    glBindBuffer(GL_ARRAY_BUFFER, vbo[0]);
    glBufferSubData(GL_ARRAY_BUFFER, 0, sizeof(glm::vec3) * debugDirection.size(), debugDirection.data());
    glBindBuffer(GL_ARRAY_BUFFER, 0);

    // ---

    debugLines.clear();
    for (int i = 0; i < 24; ++i)
    {
        glm::vec3 a = m_cubeRotation * glm::vec4{debugLinesBase[i], 0.0f};

        debugLines.push_back(a);
    }

    glBindBuffer(GL_ARRAY_BUFFER, vboDebugLines[0]);
    glBufferSubData(GL_ARRAY_BUFFER, 0, sizeof(glm::vec3) * debugLines.size(), debugLines.data());
    glBindBuffer(GL_ARRAY_BUFFER, 0);

    // ---

    debugPoints.clear();
    for (int i = 0; i < 6; ++i)
    {
        debugPointsColor[i] = glm::vec3{1.0f, 0.0f, 1.0f};
        glm::vec3 a = m_cubeRotation * glm::vec4{debugPointsBase[i], 0.0f};
        int index = static_cast<int>(floor(static_cast<float>(i) / 2.0f));

        float missingDistance = layers[i][index] - debugPositionVec[index];
        glm::vec3 filler = missingDistance * (debugDirectionVec - debugPositionVec) / (debugDirectionVec -
            debugPositionVec)[index];

        a = debugPositionVec + filler;
        a = m_cubeRotation * glm::vec4{a, 0.0f};

        debugPoints.push_back(a);
        // std::cout << a.x << ", " << a.y << ", " << a.z << std::endl;
        // std::cout << layers[i].x << ", " << layers[i].y << ", " << layers[i].z << std::endl;
    }

    float distance = 1000000000.0f;
    int index = -1;
    int counter = 0;
    float border = 1.6f * 1.001f;

    for (auto vec : debugPoints)
    {
        glm::vec3 a{vec - m_cameraTranslation};
        glm::vec3 temp = glm::inverse(m_cubeRotation) * glm::vec4{vec, 0.0f};
        // std::cout << temp.x << ", " << temp.y << ", " << temp.z << std::endl;

        if (temp.x <= border && temp.x >= -border)
            if (temp.y <= border && temp.y >= -border)
                if (temp.z <= border && temp.z >= -border)
                    if (distance > glm::length(a))
                    {
                        distance = glm::length(a);
                        index = counter;
                    }

        counter++;
    }

    glBindBuffer(GL_ARRAY_BUFFER, vboDebugPoints[0]);
    glBufferSubData(GL_ARRAY_BUFFER, 0, sizeof(glm::vec3) * debugPoints.size(), debugPoints.data());
    glBindBuffer(GL_ARRAY_BUFFER, 0);


    int indexX = -1;
    int indexY = -1;
    int indexZ = -1;
    int axis = static_cast<int>(static_cast<float>(index) / 2.0f);

    if (glfwGetMouseButton(m_window, GLFW_MOUSE_BUTTON_1) == GLFW_PRESS)
    {
        mouseLock = true;
        // std::cout << index << std::endl;
        if (index != -1)
        {
            debugPointsColor[index] = glm::vec3{0.0f, 1.0f, 1.0f};
            isCubeHit = true;
        }

        glBindBuffer(GL_ARRAY_BUFFER, vboDebugPoints[1]);
        glBufferSubData(GL_ARRAY_BUFFER, 0, sizeof(glm::vec3) * debugPointsColor.size(), debugPointsColor.data());
        glBindBuffer(GL_ARRAY_BUFFER, 0);

        // --- find hit piece

        if (index != -1)
        {
            float outerBorder = 1.6f * 1.001f;
            float innerBorder = 0.5f * 1.001f;

            glm::vec3 temp = glm::inverse(m_cubeRotation) * glm::vec4{debugPoints[index], 0.0f};;

            if (temp.x >= -outerBorder && temp.x <= -innerBorder)
                indexX = 0;
            if (temp.x >= -innerBorder && temp.x <= innerBorder)
                indexX = 1;
            if (temp.x >= innerBorder && temp.x <= outerBorder)
                indexX = 2;

            if (temp.y >= -outerBorder && temp.y <= -innerBorder)
                indexY = 0;
            if (temp.y >= -innerBorder && temp.y <= innerBorder)
                indexY = 1;
            if (temp.y >= innerBorder && temp.y <= outerBorder)
                indexY = 2;

            if (temp.z >= -outerBorder && temp.z <= -innerBorder)
                indexZ = 0;
            if (temp.z >= -innerBorder && temp.z <= innerBorder)
                indexZ = 1;
            if (temp.z >= innerBorder && temp.z <= outerBorder)
                indexZ = 2;

            // std::cout << indexX << ", " << indexY << ", " << indexZ << std::endl;
            // m_compoundCube[indexX][indexY][indexZ]->m_translation = glm::vec3{10.0f};
        }
    }
    else
    {
        mouseLock = false;
        rotationChosen = false;
        isCubeHit = false;
        lockAxis = false;
        for (int x : {0, 1, 2})
            for (int y : {0, 1, 2})
                for (int z : {0, 1, 2})
                {
                    m_compoundCube[x][y][z]->m_translation = m_compoundCube[x][y][z]->m_translationStart;
                    m_compoundCube[x][y][z]->m_orientation = m_compoundCube[x][y][z]->m_orientationStart;
                }
    }
    // ---

    if (!mouseLock)
    {
        double xClip, yClip;
        GetMousePosition(xClip, yClip);
        lockedPosition = glm::vec2(xClip, yClip);
    }

    double xClip, yClip;
    GetMousePosition(xClip, yClip);
    currentPosition = glm::vec2(xClip, yClip);

    glm::vec2 direction = currentPosition - lockedPosition;
    float mouseDistance = glm::length(direction);

    float delta = 0.0f;
    if (!lockAxis && mouseDistance >= lockDistance && isCubeHit)
    {
        auto axisRotation = std::vector<glm::vec3>{
            glm::vec3{0.0f, 0.0f, 1.0f},
            glm::vec3{0.0f, 0.0f, -1.0f},
            glm::vec3{0.0f},
            glm::vec3{0.0f},
            glm::vec3{1.0f, 0.0f, 0.0f},
            glm::vec3{-1.0f, 0.0f, 0.0f},
        };
        // std::cout << index << std::endl;

        lockedAxis = axisRotation[index];

        if (abs(direction.x) > abs(direction.y))
        {
            lockedAxis = glm::vec3{0.0f, 1.0f, 0.0f};
        }
        lockAxis = true;
    }

    if (lockAxis)
    {
        if (lockedAxis.x != 0.0f || lockedAxis.z != 0.0f)
        {
            delta = direction.y;
        }
        if (lockedAxis.y != 0.0f)
        {
            delta = -direction.x;
        }
    }

    if (mouseDistance >= lockDistance && isCubeHit)
    {
        if (!rotationChosen)
        {
            for (int x : {0, 1, 2})
                for (int y : {0, 1, 2})
                    for (int z : {0, 1, 2})
                    {
                        m_compoundCube[x][y][z]->rotationPoint = lockedAxis;
                        m_compoundCube[x][y][z]->m_translationStart = m_compoundCube[x][y][z]->m_translation;

                        m_compoundCube[x][y][z]->m_orientationStart = m_compoundCube[x][y][z]->m_orientation;
                        m_compoundCube[x][y][z]->m_orientationMid = glm::rotate(
                            glm::quat{1.0f, 0.0f, 0.0f, 0.f}, glm::radians(-90.0f) * delta,
                            lockedAxis);
                    }
            rotationChosen = true;
        }
    }
    // std::cout << mouseDistance << std::endl;
    // std::cout << direction.x << ", " << direction.y << std::endl;

    // std::cout << indexX << ", " << indexY << ", " << indexZ << std::endl;

    if (rotationChosen && isCubeHit)
    {
        for (int x : {0, 1, 2})
            for (int y : {0, 1, 2})
                for (int z : {0, 1, 2})
                {
                    if (lockedAxis.x != 0.0f)
                    {
                        if (indexX != x) continue;
                    }
                    if (lockedAxis.y != 0.0f)
                    {
                        if (indexY != y) continue;
                    }
                    if (lockedAxis.z != 0.0f)
                    {
                        if (indexZ != z) continue;
                    }
                    m_compoundCube[x][y][z]->m_orientationMid = glm::rotate(
                        glm::quat{1.0f, 0.0f, 0.0f, 0.f}, glm::radians(-90.0f) * delta,
                        lockedAxis);
                    m_compoundCube[x][y][z]->UpdateMouseAnimation(-delta, false);
                }
    }

    // ---

    double xPos, yPos;
    GetMousePosition(xPos, yPos);

    if (glfwGetMouseButton(m_window, GLFW_MOUSE_BUTTON_2) == GLFW_PRESS)
    {
        if (wasClicked)
        {
            float distance = 0.0f;
            glm::vec2 a(xPos, yPos);
            glm::vec2 b(lastXPos, lastYPos);
            glm::vec2 direction = b - a;
            distance = length(direction);
            // std::cout << distance << std::endl;

            lastXPos = xPos;
            lastYPos = yPos;

            if (distance != 0)
                m_cubeRotation = glm::mat4_cast(glm::rotate(glm::quat{1.0f, 0.0f, 0.0f, 0.f},
                                                            glm::radians(rotationSpeed) * distance,
                                                            glm::vec3(direction.y, -direction.x, 0.0f))) *
                    m_cubeRotation;
        }
        else
        {
            wasClicked = true;
            lastXPos = xPos;
            lastYPos = yPos;
        }
    }
    else
    {
        wasClicked = false;
    }

    if (isRotating)
    {
        rotationTime += deltaTime;
        for (int x : {0, 1, 2})
        {
            for (int y : {0, 1, 2})
            {
                for (int z : {0, 1, 2})
                {
                    if (m_compoundCube[x][y][z]->isRotating)
                        m_compoundCube[x][y][z]->UpdateAnimation(
                            static_cast<float>(rotationTime / rotationDuration),
                            wasReversed);
                }
            }
        }
        if (rotationTime >= rotationDuration)
        {
            for (int x : {0, 1, 2})
            {
                for (int y : {0, 1, 2})
                {
                    for (int z : {0, 1, 2})
                    {
                        if (m_compoundCube[x][y][z]->isRotating)
                        {
                            m_compoundCube[x][y][z]->m_orientationStart = m_compoundCube[x][y][z]->m_orientationEnd;
                            m_compoundCube[x][y][z]->m_orientation = m_compoundCube[x][y][z]->m_orientationEnd;
                            m_compoundCube[x][y][z]->m_translationStart = m_compoundCube[x][y][z]->m_translationEnd;
                            m_compoundCube[x][y][z]->m_translation = m_compoundCube[x][y][z]->m_translationEnd;
                            m_compoundCube[x][y][z]->isRotating = false;
                        }
                    }
                }
            }
            rotationTime = 0.0f;
            isRotating = false;
            wasReversed = false;
        }
        return;
    }

    // Reset Camera
    if (IsKeyPressed(GLFW_KEY_R) == GLFW_PRESS)
    {
        m_cubeRotation = glm::mat4{1.0f};
    }


    // logic
    // Activate Reverse
    if (IsKeyPressed(GLFW_KEY_KP_DECIMAL) == GLFW_PRESS ||
        IsKeyPressed(GLFW_KEY_APOSTROPHE) == GLFW_PRESS ||
        IsKeyPressed(GLFW_KEY_LEFT_SHIFT) == GLFW_PRESS)
    {
        wasReversed = true;
        reversed = true;
    }

    // Activate Middle
    if (IsKeyPressed(GLFW_KEY_LEFT_CONTROL) == GLFW_PRESS ||
        IsKeyPressed(GLFW_KEY_KP_ENTER) == GLFW_PRESS ||
        IsKeyPressed(GLFW_KEY_M) == GLFW_PRESS)
    {
        middle = true;
    }

    if (middle)
    {
        if (IsKeyPressed(GLFW_KEY_KP_4))
        {
            glm::vec3 rotation = GetRotationAxis(1);
            rotation *= -1.0f;
            if (reversed) rotation *= -1.0f;
            LogicRotate(rotation, 1);
            reversed = false;
            middle = false;
            isRotating = true;
            return;
        }
        if (IsKeyPressed(GLFW_KEY_KP_6))
        {
            glm::vec3 rotation = GetRotationAxis(1);
            if (reversed) rotation *= -1.0f;
            LogicRotate(rotation, 1);
            reversed = false;
            middle = false;
            isRotating = true;
            return;
        }

        if (IsKeyPressed(GLFW_KEY_KP_8))
        {
            glm::vec3 rotation = GetRotationAxis(0);
            rotation *= -1.0f;
            if (reversed) rotation *= -1.0f;
            LogicRotate(rotation, 1);
            reversed = false;
            middle = false;
            isRotating = true;
            return;
        }
        if (IsKeyPressed(GLFW_KEY_KP_2))
        {
            glm::vec3 rotation = GetRotationAxis(0);
            if (reversed) rotation *= -1.0f;
            LogicRotate(rotation, 1);
            reversed = false;
            middle = false;
            isRotating = true;
            return;
        }

        if (IsKeyPressed(GLFW_KEY_KP_5))
        {
            glm::vec3 rotation = GetRotationAxis(2);
            rotation *= 1.0f;
            if (reversed) rotation *= -1.0f;
            LogicRotate(rotation, 1);
            reversed = false;
            middle = false;
            isRotating = true;
            return;
        }
        if (IsKeyPressed(GLFW_KEY_KP_0))
        {
            glm::vec3 rotation = GetRotationAxis(2);
            if (reversed) rotation *= -1.0f;
            LogicRotate(rotation, 1);
            reversed = false;
            middle = false;
            isRotating = true;
            return;
        }
        return;
    }

    // Left (L + L')
    if (IsKeyPressed(GLFW_KEY_KP_4))
    {
        glm::vec3 rotation = GetRotationAxis(0);

        int index = 0;
        if (rotation.x < 0.0f || rotation.y < 0.0f || rotation.z < 0.0f) index = 2;
        if (reversed)
        {
            rotation *= -1.0f;
            index = index == 0 ? 0 : 2;
        }
        LogicRotate(rotation, index);
        reversed = false;
        isRotating = true;
        return;
    }

    // Right (R + R')
    if (IsKeyPressed(GLFW_KEY_KP_6))
    {
        glm::vec3 rotation = GetRotationAxis(0);

        int index = 0;
        rotation *= -1.0f;
        if (rotation.x < 0.0f || rotation.y < 0.0f || rotation.z < 0.0f) index = 2;
        if (reversed)
        {
            rotation *= -1.0f;
            index = index == 0 ? 0 : 2;
        }
        LogicRotate(rotation, index);
        reversed = false;
        isRotating = true;
        return;
    }

    // Up (U + U')
    if (IsKeyPressed(GLFW_KEY_KP_8))
    {
        glm::vec3 rotation = GetRotationAxis(1);

        int index = 0;
        rotation *= -1.0f;
        if (rotation.x < 0.0f || rotation.y < 0.0f || rotation.z < 0.0f) index = 2;
        if (reversed)
        {
            rotation *= -1.0f;
            index = index == 0 ? 0 : 2;
        }
        LogicRotate(rotation, index);
        reversed = false;
        isRotating = true;
        return;
    }

    // Down (D + D')
    if (IsKeyPressed(GLFW_KEY_KP_2))
    {
        glm::vec3 rotation = GetRotationAxis(1);

        int index = 0;
        if (rotation.x < 0.0f || rotation.y < 0.0f || rotation.z < 0.0f) index = 2;
        if (reversed)
        {
            rotation *= -1.0f;
            index = index == 0 ? 0 : 2;
        }
        LogicRotate(rotation, index);
        reversed = false;
        isRotating = true;
        return;
    }

    // Front (F + F')
    if (IsKeyPressed(GLFW_KEY_KP_5))
    {
        glm::vec3 rotation = GetRotationAxis(2);

        int index = 0;
        rotation *= -1.0f;
        if (rotation.x < 0.0f || rotation.y < 0.0f || rotation.z < 0.0f) index = 2;
        if (reversed)
        {
            rotation *= -1.0f;
            index = index == 0 ? 0 : 2;
        }
        LogicRotate(rotation, index);
        reversed = false;
        isRotating = true;
        return;
    }

    // Back (B + B')
    if (IsKeyPressed(GLFW_KEY_KP_0))
    {
        glm::vec3 rotation = GetRotationAxis(2);

        int index = 0;
        if (rotation.x < 0.0f || rotation.y < 0.0f || rotation.z < 0.0f) index = 2;
        if (reversed)
        {
            rotation *= -1.0f;
            index = index == 0 ? 0 : 2;
        }
        LogicRotate(rotation, index);
        reversed = false;
        isRotating = true;
    }
}


std::pair<std::vector<std::tuple<int, int, int>>, std::vector<std::tuple<int, int, int>>> Game::GetRotationMap(
    glm::vec3 rotation, int index)
{
    std::vector<std::tuple<int, int, int>> edgeRot{};
    std::vector<std::tuple<int, int, int>> cornerRot{};

    auto edgeRotHelper = std::vector{
        std::tuple(0, 0),
        std::tuple(0, 2),
        std::tuple(2, 2),
        std::tuple(2, 0)
    };

    auto cornerRotHelper = std::vector{
        std::tuple(0, 1),
        std::tuple(1, 2),
        std::tuple(2, 1),
        std::tuple(1, 0)
    };

    int xE, yE, zE;
    int xC, yC, zC;
    for (int i = 0; i < 4; i++)
    {
        if (rotation.x != 0.0f)
        {
            xE = index;
            yE = std::get<0>(edgeRotHelper[i]);
            zE = std::get<1>(edgeRotHelper[i]);
            xC = index;
            yC = std::get<0>(cornerRotHelper[i]);
            zC = std::get<1>(cornerRotHelper[i]);
        }
        else if (rotation.y != 0.0f)
        {
            xE = std::get<0>(edgeRotHelper[i]);
            yE = index;
            zE = std::get<1>(edgeRotHelper[i]);
            xC = std::get<0>(cornerRotHelper[i]);
            yC = index;
            zC = std::get<1>(cornerRotHelper[i]);
        }
        else
        {
            xE = std::get<0>(edgeRotHelper[i]);
            yE = std::get<1>(edgeRotHelper[i]);
            zE = index;
            xC = std::get<0>(cornerRotHelper[i]);
            yC = std::get<1>(cornerRotHelper[i]);
            zC = index;
        }
        edgeRot.emplace_back(std::make_tuple(xE, yE, zE));
        cornerRot.emplace_back(std::make_tuple(xC, yC, zC));
    }

    if (rotation.x < 0.0f || rotation.y > 0.0f || rotation.z < 0.0f)
    {
        std::reverse(edgeRot.begin(), edgeRot.end());
        std::reverse(cornerRot.begin(), cornerRot.end());
    }


    return std::make_pair(edgeRot, cornerRot);
}


void Game::LogicRotate(glm::vec3& rotation, int index)
{
    sound.OverlapPlayback();
    auto rotations = GetRotationMap(rotation, index);

    Rotate(rotations.first, rotation, index);
    Rotate(rotations.second, rotation, index);
}


void Game::Rotate(const std::vector<std::tuple<int, int, int>>& rot, const glm::vec3& rotation, int index)
{
    std::shared_ptr<CubieRenderer> tempCubie = nullptr;
    glm::vec3 lastPosition{};
    glm::vec3 newPosition{};

    // std::cout << rotation.x << ", " << rotation.y << ", " << rotation.z << std::endl;
    // std::cout << index << std::endl;

    int x = 1;
    int y = 1;
    int z = 1;
    if (rotation.x != 0.0f)x = index;
    if (rotation.y != 0.0f)y = index;
    if (rotation.z != 0.0f)z = index;

    m_compoundCube[x][y][z]->isRotating = true;
    m_compoundCube[x][y][z]->rotationPoint = rotation;
    m_compoundCube[x][y][z]->m_orientationStart = m_compoundCube[x][y][z]->m_orientation;
    m_compoundCube[x][y][z]->m_orientationEnd =
        glm::rotate(glm::quat{1.0f, 0.0f, 0.0f, 0.f}, glm::radians(90.0f),
                    rotation) * m_compoundCube[x][y][z]->m_orientation;
    // if (wasReversed) m_compoundCube[x][y][z]->rotationPoint *= -1.0f;
    // m_compoundCube[x][y][z]->rotationPoint *= -1.0f;

    for (int i = 0; i < 5; i++)
    {
        const int x = i == 4 ? 0 : std::get<0>(rot[i]);
        const int y = i == 4 ? 0 : std::get<1>(rot[i]);
        const int z = i == 4 ? 0 : std::get<2>(rot[i]);
        const int prevX = i == 0 ? 0 : std::get<0>(rot[i - 1]);
        const int prevY = i == 0 ? 0 : std::get<1>(rot[i - 1]);
        const int prevZ = i == 0 ? 0 : std::get<2>(rot[i - 1]);
        if (i == 0)
        {
            newPosition = m_compoundCube[x][y][z]->m_translation;
            m_compoundCube[x][y][z]->isRotating = true;

            tempCubie = m_compoundCube[x][y][z];
            m_compoundCube[x][y][z] = nullptr;
        }
        else if (i == 4)
        {
            tempCubie->m_translationStart = tempCubie->m_translation;
            tempCubie->m_translationEnd = newPosition;
            tempCubie->rotationPoint = -glm::vec3{rotation.x, rotation.y, rotation.z};
            if (wasReversed) tempCubie->rotationPoint *= -1.0f;
            // if (index == 1) tempCubie->rotationPoint = glm::vec3{0.0f};
            tempCubie->CalculateRotationPoint();

            tempCubie->m_orientationStart = tempCubie->m_orientation;
            tempCubie->m_orientationEnd = glm::rotate(glm::quat{1.0f, 0.0f, 0.0f, 0.f}, glm::radians(90.0f), rotation) *
                tempCubie->m_orientation;

            m_compoundCube[prevX][prevY][prevZ] = tempCubie;
            tempCubie = nullptr;
        }
        else
        {
            m_compoundCube[x][y][z]->isRotating = true;

            lastPosition = m_compoundCube[x][y][z]->m_translation;
            m_compoundCube[x][y][z]->m_translationStart = lastPosition;
            m_compoundCube[x][y][z]->m_translationEnd = newPosition;
            newPosition = lastPosition;
            m_compoundCube[x][y][z]->rotationPoint = -glm::vec3{rotation.x, rotation.y, rotation.z};
            if (wasReversed) m_compoundCube[x][y][z]->rotationPoint *= -1.0f;
            // if (index == 1) m_compoundCube[x][y][z]->rotationPoint = glm::vec3{0.0f};
            m_compoundCube[x][y][z]->CalculateRotationPoint();

            m_compoundCube[x][y][z]->m_orientationStart = m_compoundCube[x][y][z]->m_orientation;
            m_compoundCube[x][y][z]->m_orientationEnd = glm::rotate(
                glm::quat{1.0f, 0.0f, 0.0f, 0.f}, glm::radians(90.0f),
                rotation) * m_compoundCube[x][y][z]->m_orientation;

            m_compoundCube[prevX][prevY][prevZ] = m_compoundCube[x][y][z];
            m_compoundCube[x][y][z] = nullptr;
        }
    }
}


void Game::Render(GLfloat aspectRatio)
{
    UpdateGlobalMatrix(aspectRatio);

    for (int x : {0, 1, 2})
    {
        for (int y : {0, 1, 2})
        {
            for (int z : {0, 1, 2})
            {
                m_compoundCube[x][y][z]->Render(m_cubeRotation);
            }
        }
    }

    // debug direction
    glUseProgram(m_shaderProgram);
    glBindVertexArray(vao);

    glm::mat4 modelMatrix = glm::translate(glm::mat4(1.0f), glm::vec3{0.0f});

    glUniformMatrix4fv(m_transformLocation, 1, GL_FALSE, glm::value_ptr(modelMatrix));
    glLineWidth(3.0f);
    glDrawArrays(GL_LINES, 0, 2);

    glBindVertexArray(0);
    glUseProgram(0);

    // debug lines

    glUseProgram(m_shaderProgramDebugLines);
    glBindVertexArray(vaoDebugLines);

    modelMatrix = glm::translate(glm::mat4(1.0f), glm::vec3{0.0f});

    glUniformMatrix4fv(m_transformLocationDebugLines, 1, GL_FALSE, glm::value_ptr(modelMatrix));
    glLineWidth(3.0f);
    glDrawArrays(GL_LINES, 0, 24);

    glBindVertexArray(0);
    glUseProgram(0);

    // debug points

    glUseProgram(m_shaderProgramDebugPoints);
    glBindVertexArray(vaoDebugPoints);

    modelMatrix = glm::translate(glm::mat4(1.0f), glm::vec3{0.0f});

    glUniformMatrix4fv(m_transformLocationDebugPoints, 1, GL_FALSE, glm::value_ptr(modelMatrix));
    glPointSize(25.0f);
    glDrawArrays(GL_POINTS, 0, 6);

    glBindVertexArray(0);
    glUseProgram(0);
}

bool Game::IsKeyPressed(const int key)
{
    if (glfwGetKey(m_window, key) == GLFW_PRESS && !m_keyStates[key])
    {
        m_keyStates[key] = true;
        return true;
    }
    if (glfwGetKey(m_window, key) == GLFW_RELEASE)
        m_keyStates[key] = false;

    return false;
}


void Game::ClearResources()
{
    glDeleteBuffers(1, &m_matricesUbo);
    music.ClearResources();
    sound.ClearResources();
    alcMakeContextCurrent(nullptr);
    alcDestroyContext(m_audioContext);
    alcCloseDevice(m_audioDevice);

    glDeleteVertexArrays(1, &vao);
    glDeleteBuffers(2, vbo);
    glDeleteProgram(m_shaderProgram);
}

void Game::UpdateGlobalMatrix(const float aspectRatio)
{
    const glm::mat4 PROJECTION_MATRIX = glm::perspective(glm::radians(45.0f), aspectRatio, 0.1f, 100.0f);
    const glm::mat4 VIEW_MATRIX =
        glm::inverse(glm::translate(glm::mat4(1.0f), m_cameraTranslation) * glm::mat4_cast(m_cameraOrientation));

    const glm::mat4 GLOBAL_MATRIX = PROJECTION_MATRIX * VIEW_MATRIX;
    viewProjectionMatrix = GLOBAL_MATRIX;

    glBindBuffer(GL_UNIFORM_BUFFER, m_matricesUbo);
    glBufferSubData(GL_UNIFORM_BUFFER, 0, sizeof(glm::mat4), glm::value_ptr(GLOBAL_MATRIX));
    glBufferSubData(GL_UNIFORM_BUFFER, sizeof(glm::mat4), sizeof(glm::mat4), glm::value_ptr(PROJECTION_MATRIX));
    glBufferSubData(GL_UNIFORM_BUFFER, 2 * sizeof(glm::mat4), sizeof(glm::mat4), glm::value_ptr(VIEW_MATRIX));
    glBindBuffer(GL_UNIFORM_BUFFER, 0);
}
