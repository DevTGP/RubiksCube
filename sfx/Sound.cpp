#include "Sound.h"

#include <iostream>
#include <string>
#include <AL/alext.h>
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
    std::cout << source << std::endl;

    float pitch = m_pitch_generator(gen);
    float volume = m_volume_generator(gen);
    
    alSourcei(source, AL_BUFFER, static_cast<ALint>(m_samples[m_sample_generator(gen)]));
    CheckAlError(); 

    alSourcef(source, AL_PITCH, pitch*0.8f);
    alSourcef(source, AL_GAIN, volume);
    CheckAlError();

    alSourcePlay(source);
    CheckAlError();
}


void Sound::Initialize(GLFWwindow* window)
{
    // Preinit of all, variables with null.
    m_device = nullptr;
    m_context = nullptr;

    for (auto& source : m_samples) source = 0;
    for (auto& sample : m_sources) sample = 0;

    m_basePitch = 1.0;

    m_device = alcOpenDevice(nullptr);
    if (m_device == nullptr)
    {
        std::cerr << "No audio device found\n";
        return;
    }

    m_context = alcCreateContext(m_device, nullptr);
    if (m_context == nullptr)
    {
        GetAlcError(m_device);
        return;
    }


    if (alcMakeContextCurrent(m_context) == ALC_FALSE)
    {
        GetAlcError(m_device);
        return;
    }


    alGetError();

	alGenSources(NumSources, m_sources);
    CheckAlError();
    for (int i = 0; i < NumSamples; i++)
    {
        std::string a = "assets/sfx/sound/turn_" + std::to_string(i+1) + ".wav";
        std::cout << a << std::endl;
        const char* p = a.c_str();
        m_samples[i] = load_wav(p);
    }
}

void Sound::Update(double deltaTime)
{
}

void Sound::ClearResources()
{
    alDeleteSources(NumSources, m_sources);
    alDeleteBuffers(NumSamples, m_samples);
    alcMakeContextCurrent(nullptr);
    alcDestroyContext(m_context);
    alcCloseDevice(m_device);
    m_context = nullptr;
    m_device = nullptr;
}
