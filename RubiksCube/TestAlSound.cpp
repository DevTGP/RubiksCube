#include "TestAlSound.h"

#include <iostream>
#include <GLFW/glfw3.h>

#define DR_WAV_IMPLEMENTATION
#include <dr_wav.h>

void TestAlSound::Initialize(GLFWwindow* window)
{
	m_input_system.SetWindow(window);
	m_input_system.ObserveKey(GLFW_KEY_UP);
	m_input_system.ObserveKey(GLFW_KEY_DOWN);

	GameInterface::Initialize();

	// Preinit of all variables with null.
	m_device = nullptr;
	m_context = nullptr;

	for (auto& source : m_sources) source = 0;
	for (auto& sample : m_samples) sample = 0;

	m_device = alcOpenDevice(nullptr);
	if (m_device == nullptr)
	{
		std::cerr << "No audio device found." << "\n";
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

	// Remove eventual old errors
	alGetError();

	alGenSources(NumSources, m_sources);
	CheckAlError();

	m_samples[0] = load_wav("Hammer.wav");
}

void TestAlSound::Update(double deltaTime)
{
	m_input_system.Update();

	if (m_input_system.IsPressed(GLFW_KEY_UP))
	{
		//SimplePlayback();
	}
	else if (m_input_system.IsPressed(GLFW_KEY_DOWN))
	{
		//OverlapPlayback();
	}
}

void TestAlSound::ClearResources()
{
	alDeleteSources(NumSources, m_sources);
	alDeleteBuffers(NumSamples, m_samples);
	alcMakeContextCurrent(nullptr);
	alcDestroyContext(m_context);
	alcCloseDevice(m_device);
	m_context = nullptr;
	m_device = nullptr;
}

ALuint TestAlSound::load_wav(const char* path)
{
	unsigned int channels, sampleRate;
	drwav_uint64 framecount;

	drwav_int16* pcm = drwav_open_file_and_read_pcm_frames_s16(path, &channels, &sampleRate, &framecount, nullptr);
	ALuint buffer = 0;
	alGenBuffers(1, &buffer);
	CheckAlError();

	alBufferData(buffer, channels == 2 ? AL_FORMAT_STEREO16 : AL_FORMAT_MONO16,
	             pcm,
	             static_cast<ALsizei>(framecount * channels * sizeof(drwav_int16)),
	             static_cast<ALsizei>(sampleRate));
	CheckAlError();

	drwav_free(pcm,nullptr);
	return buffer;
}

void TestAlSound::SimplePlayback() const
{
	alGetError();
	ALint state;
	alGetSourcei(m_sources[0], AL_SOURCE_STATE, &state);

	if (state == AL_PLAYING) alSourceStop(m_sources[0]);

	// works only if initial or stopped.
	alSourcei(m_sources[0], AL_BUFFER, static_cast<ALint>(m_samples[0]));
	CheckAlError();

	alSourcef(m_sources[0], AL_PITCH, 1.0f);
	alSourcef(m_sources[0], AL_GAIN, 1.0f);
	CheckAlError();

	alSourcePlay(m_sources[0]);
	CheckAlError();
}

void TestAlSound::OverlapPlayback() const
{}

void TestAlSound::GetAlcError(ALCdevice* device)
{
	const ALCenum error = alcGetError(device);
	if (error != ALC_NO_ERROR)
	{
		const ALCchar* text = alcGetString(device, error);
		if (text == nullptr)
		{
			std::cerr << "Unknown ALC error: " << error << "\n";
		}
		else
		{
			std::cerr << "ALC error: " << text << "\n";
		}
	}
}

void TestAlSound::CheckAlError()
{
	const ALenum error = alGetError();
	if (error != AL_NO_ERROR)
	{
		const char* text = alGetString(error);
		if (text == nullptr)
		{
			std::cerr << "No context activated with alcMakeContextCurrent " << error << "\n";
		}
		else
		{
			std::cerr << "AL error: " << text << "\n";
		}
	}
}
