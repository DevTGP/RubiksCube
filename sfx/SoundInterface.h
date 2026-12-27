#pragma once
#include <AL/al.h>
#include <AL/alc.h>
#include <GLFW/glfw3.h>

class SoundInterface
{
public:
    SoundInterface() = default;
    virtual void Initialize(GLFWwindow* window) = 0;
    virtual void Update(double deltaTime) = 0;
    virtual void ClearResources() = 0;

    float m_basePitch;

    // Load wav file
    static ALuint load_wav(const char* path);

    // Error handling.

    static void GetAlcError(ALCdevice* device);

    static void CheckAlError();
};
