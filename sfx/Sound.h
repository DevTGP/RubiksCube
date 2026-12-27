#pragma once
#include <random>

#include "SoundInterface.h"

class Sound : public SoundInterface
{
public:
    Sound() = default;
    void OverlapPlayback();
    void Initialize(GLFWwindow* window) override;
    void Update(double deltaTime) override;
    void ClearResources() override;

private:
    // Playback channels.
    static constexpr ALsizei NumSources = 16;
    
    ALuint m_sources[NumSources];

    // Search free source.
    ALuint acquire_source() const;

    // Sample array.
    static constexpr ALsizei NumSamples = 25;
    ALuint m_samples[NumSamples];


    std::random_device rd; // entropy source
    std::mt19937 gen; // Mersenne Twister engine

    std::uniform_real_distribution<float> m_volume_generator{1.2f, 1.5f};
    std::uniform_real_distribution<float> m_pitch_generator{0.9f, 1.1f};
    std::uniform_int_distribution<int> m_sample_generator{0, NumSamples - 1};
};
