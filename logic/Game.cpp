#include "Game.h"


Game::Game() : Application() {}


void Game::Initialize([[maybe_unused]] GLFWwindow* window)
{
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
                m_compoundCube[x][y][z] = CubieRenderer();
                m_compoundCube[x][y][z].SetPosition(x - 1, y - 1, z - 1, 1.05f);
                m_compoundCube[x][y][z].CreateMesh();
                m_compoundCube[x][y][z].Initialize();
            }
        }
    }
}


void Game::Update(GLdouble deltaTime)
{
    if (glfwGetKey(m_window, GLFW_KEY_A) == GLFW_PRESS)
    {
        m_cubeRotation = glm::rotate(m_cubeRotation, -glm::radians(rotationSpeed) * static_cast<float>(deltaTime),
                                     glm::vec3(0.0f, 1.0f, 0.0f));
    }
    if (glfwGetKey(m_window, GLFW_KEY_D) == GLFW_PRESS)
    {
        m_cubeRotation = glm::rotate(m_cubeRotation, glm::radians(rotationSpeed) * static_cast<float>(deltaTime),
                                     glm::vec3(0.0f, 1.0f, 0.0f));
    }
    if (glfwGetKey(m_window, GLFW_KEY_W) == GLFW_PRESS)
    {
        m_cubeRotation = glm::rotate(m_cubeRotation, glm::radians(rotationSpeed) * static_cast<float>(deltaTime),
                                     glm::vec3(1.0f, 0.0f, 0.0f));
    }
    if (glfwGetKey(m_window, GLFW_KEY_S) == GLFW_PRESS)
    {
        m_cubeRotation = glm::rotate(m_cubeRotation, -glm::radians(rotationSpeed) * static_cast<float>(deltaTime),
                                     glm::vec3(1.0f, 0.0f, 0.0f));
    }
    if (glfwGetKey(m_window, GLFW_KEY_Q) == GLFW_PRESS)
    {
        m_cubeRotation = glm::rotate(m_cubeRotation, glm::radians(rotationSpeed) * static_cast<float>(deltaTime),
                                     glm::vec3(0.0f, 0.0f, 1.0f));
    }
    if (glfwGetKey(m_window, GLFW_KEY_E) == GLFW_PRESS)
    {
        m_cubeRotation = glm::rotate(m_cubeRotation, -glm::radians(rotationSpeed) * static_cast<float>(deltaTime),
                                     glm::vec3(0.0f, 0.0f, 1.0f));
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
                m_compoundCube[x][y][z].Render(m_cubeRotation);
            }
        }
    }
}


void Game::ClearResources()
{
    glDeleteBuffers(1, &m_matricesUbo);
}

void Game::UpdateGlobalMatrix(const float aspectRatio)
{
    const glm::mat4 PROJECTION_MATRIX = glm::perspective(glm::radians(45.0f), aspectRatio, 0.1f, 100.0f);
    const glm::mat4 VIEW_MATRIX =
        glm::inverse(glm::translate(glm::mat4(1.0f), m_cameraTranslation) * glm::mat4_cast(m_cameraOrientation));

    const glm::mat4 GLOBAL_MATRIX = PROJECTION_MATRIX * VIEW_MATRIX;

    glBindBuffer(GL_UNIFORM_BUFFER, m_matricesUbo);
    glBufferSubData(GL_UNIFORM_BUFFER, 0, sizeof(glm::mat4), glm::value_ptr(GLOBAL_MATRIX));
    glBufferSubData(GL_UNIFORM_BUFFER, sizeof(glm::mat4), sizeof(glm::mat4), glm::value_ptr(PROJECTION_MATRIX));
    glBufferSubData(GL_UNIFORM_BUFFER, 2 * sizeof(glm::mat4), sizeof(glm::mat4), glm::value_ptr(VIEW_MATRIX));
    glBindBuffer(GL_UNIFORM_BUFFER, 0);
}
