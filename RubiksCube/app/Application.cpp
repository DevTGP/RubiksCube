#include "Application.h"

#include <algorithm>
#include <iostream>

void APIENTRY openGLDebugCallback(GLenum source, GLenum type, GLuint id, GLenum severity,
                                  [[maybe_unused]] GLsizei length, const GLchar *message,
                                  [[maybe_unused]] const void *userData)
{
    if (severity == GL_DEBUG_SEVERITY_NOTIFICATION)
        return;

    std::cerr << "|''''''''''   OpenGL Debug Message   ''''''''''|\n";
    std::cerr << "| Message : " << message << "\n";
    std::cerr << "| Source  : " << source << "\n";
    std::cerr << "| Type    : " << type << "\n";
    std::cerr << "| ID      : " << id << "\n";
    std::cerr << "| Severity: " << severity << "\n";
    std::cerr << "|______________________________________________|\n";

    if (severity == GL_DEBUG_SEVERITY_HIGH)
        std::cerr << "Critical Bug Detected\n";
}

void Application::initializeSystem()
{
    glfwInit();
    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 4);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);
    glfwWindowHint(GLFW_OPENGL_DEBUG_CONTEXT, true);

    GLFWwindow *window = glfwCreateWindow(1024, 768, "Rubik's Cube", nullptr, nullptr);
    glfwMakeContextCurrent(window);

    glewExperimental = GL_TRUE;
    glewInit();

    glEnable(GL_DEBUG_OUTPUT);
    glEnable(GL_DEBUG_OUTPUT_SYNCHRONOUS);
    glDebugMessageCallback(openGLDebugCallback, nullptr);
    glDebugMessageControl(GL_DONT_CARE, GL_DONT_CARE, GL_DONT_CARE, 0, nullptr, GL_TRUE);

    glEnable(GL_CULL_FACE);

    // gUsedInterface->Initialize(window);

    m_window = window;
}

void Application::runSystemLoop()
{
    double lastTime = glfwGetTime();
    double timeDifference = 0.0;

    while (!glfwWindowShouldClose(m_window))
    {
        glfwPollEvents();

        timeDifference = std::min(0.1, timeDifference);
        // gUsedInterface->Update(timeDifference);

        int screenWidth, screenHeight;
        glfwGetFramebufferSize(m_window, &screenWidth, &screenHeight);
        [[maybe_unused]] float aspectRatio = static_cast<float>(screenWidth) / static_cast<float>(screenHeight);

        glViewport(0, 0, screenWidth, screenHeight);
        glEnable(GL_DEPTH_TEST);
        glDepthFunc(GL_LEQUAL);

        // glClearColor(.0f, .0f, .0f, .0f);
        glClearColor(.4f, .15f, .6f, .0f);
        glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

        // gUsedInterface->Render(aspectRatio);
        glfwSwapBuffers(m_window);
        glfwSwapInterval(1);

        double currentTime = glfwGetTime();
        timeDifference = currentTime - lastTime;
        lastTime = currentTime;
    }
}

void Application::shutdownSystem()
{
    // gUsedInterface->ClearResources();
    glfwTerminate();
}
