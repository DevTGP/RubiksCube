#include "TestAlSound.h"

#include <iostream>
#include <GLFW/glfw3.h>

#define DR_WAV_IMPLEMENTATION // stbi_image.h
#include <dr_wav.h>

TestAlSound::TestAlSound() :
gen(rd()), m_volume_generator(0.5f, 0.9f),
m_pitch_generator(0.95f, 1.05f)
{
	// Preinit of all, variables with null.
	m_device = nullptr;
	m_context = nullptr;

	for (auto& source : m_sources) source = 0;
	for (auto& sample : m_samples) sample = 0;

	m_music_sample = 0;
	m_music_source = 0;

	m_basePitch = 1.0;
}

void TestAlSound::Initialize(GLFWwindow* window)
{
	m_input_system.setWindow(window);
	m_input_system.ObserveKey(GLFW_KEY_UP);
	m_input_system.ObserveKey(GLFW_KEY_DOWN);
	m_input_system.ObserveKey(GLFW_KEY_SPACE);
	m_input_system.ObserveKey(GLFW_KEY_KP_ADD);
	m_input_system.ObserveKey(GLFW_KEY_KP_SUBTRACT);



	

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

	alGenSources(NumSources, m_sources);
	CheckAlError();


	m_samples[0] = load_wav("Hammer.wav");


	// Music.
	alGenSources(1, &m_music_source);
	CheckAlError();
	m_music_sample = load_wav("Music.wav");

	alSourcei(m_music_source, AL_BUFFER, static_cast<ALint>(m_music_sample));
	CheckAlError();
	alSourcef(m_music_source, AL_PITCH, 1.0f);
	alSourcef(m_music_source, AL_GAIN, 1.0f);
	CheckAlError();

}

void TestAlSound::Update(double deltaTime)
{
	m_input_system.Update();
	
	if (m_input_system.IsPressed(GLFW_KEY_UP))
		SimplePlayback();
	if (m_input_system.IsPressed(GLFW_KEY_DOWN))
		OverlapPlayback();
	if (m_input_system.IsPressed(GLFW_KEY_SPACE))
		alSourceStop(m_music_source);

	if (m_input_system.IsDown(GLFW_KEY_KP_ADD))
		m_basePitch *= 1.0001f;
	if (m_input_system.IsDown(GLFW_KEY_KP_SUBTRACT))
		m_basePitch *= 0.9999f;


	alSourcef(m_music_source, AL_PITCH, m_basePitch);


	// Check music.
	ALint music_state;
	alGetSourcei(m_music_source, AL_SOURCE_STATE, &music_state);
	if (music_state != AL_PLAYING)
	{
		
		alSourcePlay(m_music_source);
		CheckAlError();
	}

}

void TestAlSound::ClearResources()
{
	alDeleteSources(1, &m_music_source);
	alDeleteBuffers(1, &m_music_sample);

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
	drwav_uint64 frameCount;

	drwav_int16* pcm = drwav_open_file_and_read_pcm_frames_s16(path, &channels, &sampleRate, 
		&frameCount, nullptr);

	ALuint buffer = 0;
	alGenBuffers(1, &buffer);
	CheckAlError();

	alBufferData(buffer, channels == 1 ? AL_FORMAT_MONO16 : AL_FORMAT_STEREO16,
		pcm,
		static_cast<ALsizei> (channels * frameCount * sizeof(drwav_int16)),
		static_cast<ALsizei> (sampleRate));
	CheckAlError();


	drwav_free(pcm, nullptr);
	return buffer;
}

void TestAlSound::SimplePlayback() const
{
	alGetError();

	ALint state;
	alGetSourcei(m_sources[0], AL_SOURCE_STATE, &state);
	if (state == AL_PLAYING)
	 	alSourceStop(m_sources[0]);

	// works only if initial or stopped.
	alSourcei(m_sources[0], AL_BUFFER, static_cast<ALint>(m_samples[0]));
	CheckAlError();

	alSourcef(m_sources[0], AL_PITCH, 1.0f);
	alSourcef(m_sources[0], AL_GAIN, 1.0f);
	CheckAlError();

	alSourcePlay(m_sources[0]);
	CheckAlError();

}

void TestAlSound::OverlapPlayback()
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

ALuint TestAlSound::acquire_source() const
{
	for ( auto source : m_sources)
	{
		ALint state;
		alGetSourcei(source, AL_SOURCE_STATE, &state);
		if (state != AL_PLAYING)
			return source;

	}

	alSourceStop(m_sources[0]);
	return m_sources[0];
}

void TestAlSound::GetAlcError(ALCdevice* device)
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

void TestAlSound::CheckAlError()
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



