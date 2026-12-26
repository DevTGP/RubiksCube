#pragma once

#include "SoundInterface.h"

class Music : public SoundInterface
{
public:
    Music() = default;
    void SimplePlayback() const;
    void Initialize(GLFWwindow* window) override;
    void Update(double deltaTime) override;
    void ClearResources() override;

private:
    // Background music.
    ALuint m_music_sample[1];
    ALuint m_music_source[1];
};
