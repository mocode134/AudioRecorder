#pragma once
#include <mmdeviceapi.h>
#include <wrl/client.h>
#include <audioclient.h>

class AudioCapture{
	public:
		bool initialize();
		~AudioCapture();
	private:
		Microsoft::WRL::ComPtr<IMMDeviceEnumerator> deviceEnum;
		Microsoft::WRL::ComPtr<IMMDevice> device;
		Microsoft::WRL::ComPtr<IAudioClient> audioClient;
		bool comStarted = false;
		WAVEFORMATEX* result = nullptr;
};

