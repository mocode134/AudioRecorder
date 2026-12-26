#pragma once
#include <filesystem>
#include <fstream>
#include <mmdeviceapi.h>
#include <wrl/client.h>

class AudioCapture{
	public:
		bool initialize();
		~AudioCapture();
	private:
		Microsoft::WRL::ComPtr<IMMDeviceEnumerator> deviceEnum;
		Microsoft::WRL::ComPtr<IMMDevice> device;
};

