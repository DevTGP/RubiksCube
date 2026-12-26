#include "SoundInterface.h"

#include <iostream>
#define DR_WAV_IMPLEMENTATION // stbi_image.h
#include <dr_wav.h>

void SoundInterface::GetAlcError(ALCdevice* device)
{
    const ALCenum error = alcGetError(device);
    if (error != ALC_NO_ERROR)
    {
        const ALCchar* text = alcGetString(device, error);
        if (text == nullptr)
            std::cerr << "Unknown Alc error\n";
        else
            std::cerr << "AlcError: " << text << "\n";
    }
}

void SoundInterface::CheckAlError()
{
    const ALenum error = alGetError();
    if (error != AL_NO_ERROR)
    {
        const char* text = alGetString(error);
        if (text == nullptr)
            std::cerr << "No context activated with alcMakeContextCurrent \n";
        else
            std::cerr << "AlError: " << text << "\n";
    }
}

ALuint SoundInterface::load_wav(const char* path)
{
    unsigned int channels, sampleRate;
    drwav_uint64 frameCount;

    drwav_int16* pcm = drwav_open_file_and_read_pcm_frames_s16(path, &channels, &sampleRate,
                                                               &frameCount, nullptr);

    ALuint buffer = 0;
    alGenBuffers(1, &buffer);
    CheckAlError();

    alBufferData(buffer, channels == 1 ? AL_FORMAT_MONO16 : AL_FORMAT_STEREO16,
                 pcm,
                 static_cast<ALsizei>(channels * frameCount * sizeof(drwav_int16)),
                 static_cast<ALsizei>(sampleRate));
    CheckAlError();


    drwav_free(pcm, nullptr);
    return buffer;
}
