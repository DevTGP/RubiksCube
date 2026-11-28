#include "Game.h"

#include <memory>

void Game::initialize([[maybe_unused]] GLFWwindow *window)
{
    m_compoundCube = std::make_unique<CompoundCube>();
    m_compoundCube->initialize();
}

void Game::update([[maybe_unused]] double deltaTime)
{
    m_compoundCube->update();
}

void Game::render([[maybe_unused]] float aspectRatio)
{
    m_compoundCube->render();
}

void Game::clearResources()
{
    m_compoundCube->clearResources();
}
