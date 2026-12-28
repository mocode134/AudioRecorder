#include "AudioCapture.h"
#include <iostream>

bool AudioCapture::initialize() {
    HRESULT hr = CoInitializeEx(NULL, COINIT_MULTITHREADED);
    if (FAILED(hr))
    {
        std::cout << "COM initialization failed\n";
        comStarted = false;
        return false;
    }
    comStarted = true;
    hr = CoCreateInstance(__uuidof(MMDeviceEnumerator), nullptr, CLSCTX_ALL, IID_PPV_ARGS(&deviceEnum));
    if (FAILED(hr))
    {
        CoUninitialize();
        comStarted = false;
        std::cout << "Device enum could not be created\n";
        return false;
    }

    hr = deviceEnum->GetDefaultAudioEndpoint(eRender, eConsole, device.GetAddressOf());
    if (FAILED(hr))
    {
        deviceEnum.Reset();
        CoUninitialize();
        comStarted = false;
        std::cout << "Could not find default output device\n";
        return false;
    }
    std::cout << "Success";
    return true;
}
AudioCapture::~AudioCapture() {
    device.Reset();
    deviceEnum.Reset();
    if (comStarted) {
        CoUninitialize();
        comStarted = false;
    }
}