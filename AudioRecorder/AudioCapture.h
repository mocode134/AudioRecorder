#pragma once
#include <mmdeviceapi.h>
#include <wrl/client.h>
#include <audioclient.h>
#include "WavWriter.h"
class AudioCapture{
	public:
		bool initialize();
		bool start();
		~AudioCapture();
		bool readOnePacket();
		bool record(wavWriter& writer, uint32_t n);
	private:
		Microsoft::WRL::ComPtr<IMMDeviceEnumerator> deviceEnum;
		Microsoft::WRL::ComPtr<IMMDevice> device;
		Microsoft::WRL::ComPtr<IAudioClient> audioClient;
		Microsoft::WRL::ComPtr<IAudioCaptureClient> captureClient;

		bool comStarted = false;
		WAVEFORMATEX* result = nullptr;

		void cleanup() {
			if (result != nullptr) {
				CoTaskMemFree(result);
				result = nullptr;
			}
			captureClient.Reset();
			audioClient.Reset();
			device.Reset();
			deviceEnum.Reset();
			if (comStarted) {
				CoUninitialize();
			}
			comStarted = false;
		}
};

