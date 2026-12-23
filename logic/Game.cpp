#include "Game.h"


Game::Game() : Application() {}


void Game::Initialize([[maybe_unused]] GLFWwindow* window)
{
    for (int x : {0, 1, 2})
    {
        for (int y : {0, 1, 2})
        {
            for (int z : {0, 1, 2})
            {
                m_compoundCube[x][y][z] = CubieRenderer();
                m_compoundCube[x][y][z].SetPosition(x - 1, y - 1, z - 1);
                m_compoundCube[x][y][z].CreateMesh();
                m_compoundCube[x][y][z].Initialize();
            }
        }
    }
}


void Game::Update([[maybe_unused]] GLdouble deltaTime) {}


void Game::Render([[maybe_unused]] GLfloat aspectRatio) {}


void Game::ClearResources() {}
