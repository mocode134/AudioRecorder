#pragma once
#include <mmdeviceapi.h>
#include <wrl/client.h>
#include <audioclient.h>
#include "WavWriter.h"
struct captureFormat {
	uint32_t sampleRate = 0;
	uint16_t numChannels = 0;
	uint16_t bitsPerSample = 0;
	sampleFormat format = sampleFormat::Unknown;
};
class audioCapture{
	public:
		bool initialize();
		bool start();
		~audioCapture();
		bool record(wavWriter& writer, uint32_t n);
		captureFormat formatGetter() const;

	private:
		Microsoft::WRL::ComPtr<IMMDeviceEnumerator> deviceEnum;
		Microsoft::WRL::ComPtr<IMMDevice> device;
		Microsoft::WRL::ComPtr<IAudioClient> audioClient;
		Microsoft::WRL::ComPtr<IAudioCaptureClient> captureClient;

		bool comStarted = false;
		WAVEFORMATEX* result = nullptr;
		captureFormat format;
		void cleanup();
		bool silencePadding(uint64_t& framesWritten, std::chrono::steady_clock::time_point beginning,wavWriter& writer,uint64_t& total,uint64_t incomingFrames, uint64_t threshold);
};

