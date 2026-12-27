#include "Sound.h"

#include <iostream>
#include <string>


ALuint Sound::acquire_source() const
{
    for (auto source : m_sources)
    {
        ALint state;
        alGetSourcei(source, AL_SOURCE_STATE, &state);
        if (state != AL_PLAYING)
            return source;
    }

    alSourceStop(m_sources[0]);
    return m_sources[0];
}


void Sound::OverlapPlayback()
{
    ALuint source = acquire_source();

    float pitch = m_pitch_generator(gen);
    float volume = m_volume_generator(gen);

    alSourcei(source, AL_BUFFER, static_cast<ALint>(m_samples[m_sample_generator(gen)]));
    CheckAlError();

    alSourcef(source, AL_PITCH, pitch * 0.8f);
    alSourcef(source, AL_GAIN, volume * 1.5f);
    CheckAlError();

    alSourcePlay(source);
    CheckAlError();
}


void Sound::Initialize(GLFWwindow* window)
{
    for (auto& source : m_samples) source = 0;
    for (auto& sample : m_sources) sample = 0;

    m_basePitch = 1.0;


    alGetError();

    alGenSources(NumSources, m_sources);
    CheckAlError();
    for (int i = 0; i < NumSamples; i++)
    {
        std::string a = "assets/sfx/sound/turn_" + std::to_string(i + 1) + ".wav";
        const char* p = a.c_str();
        m_samples[i] = load_wav(p);
    }
}

void Sound::Update(double deltaTime) {}

void Sound::ClearResources()
{
    alDeleteSources(NumSources, m_sources);
    alDeleteBuffers(NumSamples, m_samples);
    alcMakeContextCurrent(nullptr);
}
