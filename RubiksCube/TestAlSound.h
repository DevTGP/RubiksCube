#pragma once
#include "GameInterface.h"
#include "InputSystem.h"
#include "AL/al.h"
#include "AL/alc.h"

class TestAlSound :
    public GameInterface
{
public:
    void Initialize(GLFWwindow* window) override;
    void Update(double deltaTime) override;
    void ClearResources() override;

private:
    InputSystem m_input_system;

    ALCdevice* m_device;
    ALCcontext* m_context;

    // Playback Channels
    static constexpr ALsizei NumSources = 16;
    ALuint m_sources[NumSources];

    // Sample array
    static constexpr ALsizei NumSamples = 1;
    ALuint m_samples[NumSamples];

    // Load wav file
    static ALuint load_wav(const char* path);

    // Playback

    void SimplePlayback() const;
    void OverlapPlayback() const;

    // Error handling
    static void GetAlcError(ALCdevice* device);
    static void CheckAlError();
};
