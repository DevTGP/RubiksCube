#pragma once
#include <random>

#include "GameInterface.h"
#include "InputSystem.h"
#include "AL/al.h"
#include "AL/alc.h"


class TestAlSound : public GameInterface
{
public:
	TestAlSound();
	void Initialize(GLFWwindow* window) override;
	void Update(double deltaTime) override;
	void ClearResources() override;

private:
	InputSystem m_input_system;

	ALCdevice* m_device;
	ALCcontext* m_context;

	std::random_device rd;            // entropy source
	std::mt19937 gen;           // Mersenne Twister engine

	std::uniform_real_distribution<float> m_volume_generator;
	std::uniform_real_distribution<float> m_pitch_generator;


	// Playback channels.
	static constexpr ALsizei NumSources = 16;
	ALuint m_sources[NumSources];

	// Sample array.
	static constexpr  ALsizei NumSamples = 1;
	ALuint m_samples[NumSamples];

	// Load wav file
	static ALuint load_wav(const char* path);

	// Playback
	void SimplePlayback() const;
	void OverlapPlayback();


	// Search free source.
	ALuint acquire_source() const;


	// Background music.
	ALuint m_music_sample;
	ALuint m_music_source;

	float m_basePitch;

	// Error handling.

	static void GetAlcError(ALCdevice* device);

	static void CheckAlError();
};
