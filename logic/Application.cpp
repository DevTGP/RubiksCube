#include "Application.h"

#include <algorithm>

#include "util/Debug.h"


void Application::InitializeSystem()
{
    glfwInit();
    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 4);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);
    glfwWindowHint(GLFW_OPENGL_DEBUG_CONTEXT, true);
    glfwWindowHint(GLFW_SAMPLES, 8);
    glEnable(GL_MULTISAMPLE);

    m_window = glfwCreateWindow(1024, 768, "Minecraft Würfel", nullptr, nullptr);
    glfwMakeContextCurrent(m_window);

    glewExperimental = GL_TRUE;
    glewInit();

    glEnable(GL_DEBUG_OUTPUT);
    glEnable(GL_DEBUG_OUTPUT_SYNCHRONOUS);
    glDebugMessageCallback(Debug::OpenGLDebugCallback, nullptr);
    glDebugMessageControl(GL_DONT_CARE, GL_DONT_CARE, GL_DONT_CARE, 0, nullptr,
                          GL_TRUE);

    glEnable(GL_CULL_FACE);

    Initialize(m_window);
}


void Application::RunCoreLoop()
{
    double lastTime = glfwGetTime();
    double timeDifference = 0.0;

    while (!glfwWindowShouldClose(m_window))
    {
        glfwPollEvents();

        timeDifference = std::min(0.1, timeDifference);
        Update(timeDifference);

        int screenWidth, screenHeight;
        glfwGetFramebufferSize(m_window, &screenWidth, &screenHeight);
        const float aspectRatio = static_cast<float>(screenWidth) / static_cast<float>(screenHeight);

        glViewport(0, 0, screenWidth, screenHeight);
        glEnable(GL_DEPTH_TEST);
        glDepthFunc(GL_LEQUAL);

        // glClearColor(.0f, .0f, .0f, .0f);
        glClearColor(.4f, .15f, .6f, .0f);
        glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

        Render(aspectRatio);
        glfwSwapBuffers(m_window);
        glfwSwapInterval(1);

        double currentTime = glfwGetTime();
        timeDifference = currentTime - lastTime;
        lastTime = currentTime;
    }
}


void Application::ShutdownSystem()
{
    ClearResources();
    glfwTerminate();
}
