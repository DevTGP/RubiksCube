#include "Sound.h"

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


    alSourcei(source, AL_BUFFER, static_cast<ALint>(m_samples[0]));
    CheckAlError();

    alSourcef(source, AL_PITCH, pitch);
    alSourcef(source, AL_GAIN, volume);
    CheckAlError();

    alSourcePlay(source);
    CheckAlError();
}
