#include "Game.h"


Game::Game() : Application() {}


void Game::Initialize([[maybe_unused]] GLFWwindow* window)
{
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


void Game::Update([[maybe_unused]] GLdouble deltaTime) {}


void Game::Render([[maybe_unused]] GLfloat aspectRatio)
{
    UpdateGlobalMatrix(aspectRatio);

    for (int x : {0, 1, 2})
    {
        for (int y : {0, 1, 2})
        {
            for (int z : {0, 1, 2})
            {
                m_compoundCube[x][y][z].Render();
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
        glm::inverse(glm::translate(glm::mat4(1.0f), m_cubeTranslation) * glm::mat4_cast(m_cubeOrientation));

    const glm::mat4 GLOBAL_MATRIX = PROJECTION_MATRIX * VIEW_MATRIX;

    glBindBuffer(GL_UNIFORM_BUFFER, m_matricesUbo);
    glBufferSubData(GL_UNIFORM_BUFFER, 0, sizeof(glm::mat4), glm::value_ptr(GLOBAL_MATRIX));
    glBufferSubData(GL_UNIFORM_BUFFER, sizeof(glm::mat4), sizeof(glm::mat4), glm::value_ptr(PROJECTION_MATRIX));
    glBufferSubData(GL_UNIFORM_BUFFER, 2 * sizeof(glm::mat4), sizeof(glm::mat4), glm::value_ptr(VIEW_MATRIX));
    glBindBuffer(GL_UNIFORM_BUFFER, 0);
}
