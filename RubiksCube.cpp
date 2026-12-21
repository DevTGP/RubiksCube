#define GLEW_STATIC
#include "logic/Application.h"
#include "logic/Game.h"


int main()
{
    Game game{};
    Application& application = game;

    application.InitializeSystem();
    application.RunCoreLoop();
    application.ShutdownSystem();
}
