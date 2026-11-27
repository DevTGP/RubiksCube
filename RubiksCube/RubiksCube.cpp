#include "app/Application.h"

int main()
{
    Application application{};
    application.initializeSystem();
    application.runSystemLoop();
    application.shutdownSystem();
}
