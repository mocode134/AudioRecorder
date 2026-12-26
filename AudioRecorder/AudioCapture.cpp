#include "AudioCapture.h"
#include <iostream>

bool AudioCapture::initialize() {
    HRESULT hr = CoInitializeEx(NULL, COINIT_MULTITHREADED);
    if (FAILED(hr))
    {
        std::cout << "COM initialization failed\n";
        return false;
    }
    hr = CoCreateInstance(__uuidof(MMDeviceEnumerator), nullptr, CLSCTX_ALL, IID_PPV_ARGS(&deviceEnum));
    if (FAILED(hr))
    {
        CoUninitialize();
        std::cout << "Device enum could not be created\n";
        return false;
    }
    deviceEnum->GetDefaultAudioEndpoint(eRender, eConsole, &device);
    return true;
}
