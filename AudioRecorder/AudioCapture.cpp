#include "AudioCapture.h"
#include <iostream>
#include <ksmedia.h>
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
    hr = device->Activate(__uuidof(IAudioClient), CLSCTX_ALL, nullptr, reinterpret_cast<void**>(audioClient.GetAddressOf()));
    if (FAILED(hr))
    {
        device.Reset();
        deviceEnum.Reset();
        CoUninitialize();
        comStarted = false;
        std::cout << "Could not activate the output device\n";
        return false;
    }
    hr = audioClient->GetMixFormat(&result);
    if (FAILED(hr))
    {
        audioClient.Reset();
        device.Reset();
        deviceEnum.Reset();
        CoUninitialize();
        comStarted = false;
        std::cout << "Could not get the format\n";
        return false;
    }
    std::cout << "Success";
    bool isFloat = false;

    if (result->wFormatTag == WAVE_FORMAT_EXTENSIBLE)
    {
        WAVEFORMATEXTENSIBLE* extended =
            reinterpret_cast<WAVEFORMATEXTENSIBLE*>(result);

        if (IsEqualGUID(extended->SubFormat, KSDATAFORMAT_SUBTYPE_IEEE_FLOAT))
        {
            isFloat = true;
        }
    }
    else if (result->wFormatTag == WAVE_FORMAT_IEEE_FLOAT)
    {
        isFloat = true;
    }

    if (isFloat)
    {
        std::cout << "float" << std::endl;
    }
    else
    {
        std::cout << "not float" << std::endl;
    }
    return true;
}
AudioCapture::~AudioCapture() {
    audioClient.Reset();
    device.Reset();
    deviceEnum.Reset();
    if (result != nullptr) {
        CoTaskMemFree(result);
        result = nullptr;
    }
    if (comStarted) {
        CoUninitialize();
        comStarted = false;
    }
}