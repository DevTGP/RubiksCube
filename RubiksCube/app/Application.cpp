#include "Application.h"

#include <algorithm>
#include "../helper/HelperUtil.h"

void Application::initializeSystem()
{
    initializeGLFW(1024, 768, "Rubik's Cube");
    glewExperimental = GL_TRUE;
    glewInit();
    enableDebug();

    m_game = std::make_unique<Game>();
    m_game->initialize(m_window);
}

void Application::runSystemLoop() const
{
    double lastTime = glfwGetTime();
    double timeDifference = 0.0;

    while (!glfwWindowShouldClose(m_window))
    {
        glfwPollEvents();

        timeDifference = std::min(0.1, timeDifference);
        m_game->update(timeDifference);

        int screenWidth, screenHeight;
        glfwGetFramebufferSize(m_window, &screenWidth, &screenHeight);
        [[maybe_unused]] const float ASPECT_RATIO = static_cast<float>(screenWidth) / static_cast<float>(screenHeight);

        glViewport(0, 0, screenWidth, screenHeight);
        glEnable(GL_DEPTH_TEST);
        glDepthFunc(GL_LEQUAL);
        glEnable(GL_CULL_FACE);

        glClearColor(.0f, .0f, .0f, .0f);
        glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

        m_game->render(ASPECT_RATIO);
        glfwSwapBuffers(m_window);
        glfwSwapInterval(1);

        const double CURRENT_TIME = glfwGetTime();
        timeDifference = CURRENT_TIME - lastTime;
        lastTime = CURRENT_TIME;
    }
}

void Application::shutdownSystem() const
{
    m_game->clearResources();
    glfwTerminate();
}

void Application::initializeGLFW(const int width, const int height, const char *title)
{
    glfwInit();
    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 4);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);
    glfwWindowHint(GLFW_OPENGL_DEBUG_CONTEXT, true);

    m_window = glfwCreateWindow(width, height, title, nullptr, nullptr);
    glfwMakeContextCurrent(m_window);
}

void Application::enableDebug()
{
    glEnable(GL_DEBUG_OUTPUT);
    glEnable(GL_DEBUG_OUTPUT_SYNCHRONOUS);
    glDebugMessageCallback(HelperUtil::openGLDebugCallback, nullptr);
    glDebugMessageControl(GL_DONT_CARE, GL_DONT_CARE, GL_DONT_CARE, 0, nullptr, GL_TRUE);
}
