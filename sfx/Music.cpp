#include "Music.h"

#include <iostream>


void Music::SimplePlayback() const
{
    alGetError();

    ALint state;
    alGetSourcei(m_music_source[0], AL_SOURCE_STATE, &state);
    if (state == AL_PLAYING)
        alSourceStop(m_music_source[0]);

    // works only if initial or stopped.
    alSourcei(m_music_source[0], AL_BUFFER, static_cast<ALint>(m_music_sample[0]));
    CheckAlError();

    alSourcef(m_music_source[0], AL_PITCH, 1.0f);
    alSourcef(m_music_source[0], AL_GAIN, 1.0f);
    CheckAlError();

    alSourcePlay(m_music_source[0]);
    CheckAlError();
}

void Music::Initialize(GLFWwindow* window)
{
    // Preinit of all, variables with null.
    m_device = nullptr;
    m_context = nullptr;

    for (auto& source : m_music_sample) source = 0;
    for (auto& sample : m_music_source) sample = 0;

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


    // Remove eventual old errors.
    alGetError();


    // Music.
    alGenSources(1, &m_music_source[0]);
    CheckAlError();
    m_music_sample[0] = load_wav("assets/sfx/music/sweden.wav");

    alSourcei(m_music_source[0], AL_BUFFER, static_cast<ALint>(m_music_sample[0]));
    CheckAlError();
    alSourcef(m_music_source[0], AL_PITCH, 1.0f);
    alSourcef(m_music_source[0], AL_GAIN, 1.0f);
    CheckAlError();
}

void Music::Update(double deltaTime)
{
    alSourcef(m_music_source[0], AL_PITCH, m_basePitch);


    // Check music.
    ALint music_state;
    alGetSourcei(m_music_source[0], AL_SOURCE_STATE, &music_state);
    if (music_state != AL_PLAYING)
    {
        alSourcePlay(m_music_source[0]);
        CheckAlError();
    }
}

void Music::ClearResources()
{
    alDeleteSources(1, m_music_source);
    alDeleteBuffers(1, m_music_sample);
    alcMakeContextCurrent(nullptr);
    alcDestroyContext(m_context);
    alcCloseDevice(m_device);
    m_context = nullptr;
    m_device = nullptr;
}
