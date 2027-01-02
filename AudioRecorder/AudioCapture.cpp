#include "AudioCapture.h"
#include <iostream>
#include <ksmedia.h>
#include <thread>
#include <chrono>

void audioCapture::cleanup() {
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

bool audioCapture::initialize() {
    HRESULT hr = CoInitializeEx(NULL, COINIT_MULTITHREADED);
    if (FAILED(hr))
    {
        cleanup();
        std::cout << "COM initialization failed\n";
        return false;
    }
    comStarted = true;
    hr = CoCreateInstance(__uuidof(MMDeviceEnumerator), nullptr, CLSCTX_ALL, IID_PPV_ARGS(&deviceEnum));
    if (FAILED(hr))
    {
        cleanup();
        std::cout << "Device enum could not be created\n";
        return false;
    }

    hr = deviceEnum->GetDefaultAudioEndpoint(eRender, eConsole, device.GetAddressOf());
    if (FAILED(hr))
    {
        cleanup();
        std::cout << "Could not find default output device\n";
        return false;
    }
    hr = device->Activate(__uuidof(IAudioClient), CLSCTX_ALL, nullptr, reinterpret_cast<void**>(audioClient.GetAddressOf()));
    if (FAILED(hr))
    {
        cleanup();
        std::cout << "Could not activate the output device\n";
        return false;
    }
    hr = audioClient->GetMixFormat(&result);
    if (FAILED(hr))
    {
        cleanup();
        std::cout << "Could not get the format\n";
        return false;
    }
    hr = audioClient->Initialize(AUDCLNT_SHAREMODE_SHARED, AUDCLNT_STREAMFLAGS_LOOPBACK, 10000000, 0, result, nullptr);
    if (FAILED(hr))
    {
        cleanup();
        std::cout << "Could not initialize the audio client\n";
        return false;
    }
    hr = audioClient->GetService(__uuidof(IAudioCaptureClient), reinterpret_cast<void**>(captureClient.GetAddressOf()));
    if (FAILED(hr))
    {
        cleanup();
        std::cout << "Could not get the capture client\n";
        return false;
    }

    format.bitsPerSample = result->wBitsPerSample;
    format.numChannels = result->nChannels;
    format.sampleRate = result->nSamplesPerSec;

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
        format.format = sampleFormat::IEEE_FLOAT;
    }
    else
    {
        format.format = sampleFormat::PCM;
    }   

    std::cout << "Success\n";    
    return true;
}
bool audioCapture::start(){
    HRESULT hr = audioClient->Start();
    if (FAILED(hr)) {
        std::cout << "could not start\n";
        return false;
    }
    return true;
}
audioCapture::~audioCapture() {
    cleanup();
}



bool audioCapture::record(wavWriter& writer, uint32_t n) {
    auto beginning = std::chrono::steady_clock::now();

    UINT32 packetLength = 0;
    BYTE* data = nullptr;
    UINT32 frames = 0;
    DWORD flags = 0;
    bool writeTrue = true;

    uint64_t total = 0;
    uint64_t framesWritten = 0;
    const uint64_t tolerance = result->nSamplesPerSec * 20 / 1000;


    HRESULT hr;
    if (!start()) {
        return false;
    }


    while (std::chrono::steady_clock::now() - beginning < std::chrono::seconds(n)) {

        hr = captureClient->GetNextPacketSize(&packetLength);
        if (FAILED(hr))
        {
            std::cout << "GetNextPacketSize failed\n";
            return false;
        }

        while (packetLength > 0) {
            hr = captureClient->GetBuffer(&data, &frames, &flags, nullptr, nullptr);
            if (FAILED(hr))
            {
                std::cout << "GetBuffer failed\n";
                return false;
            }

            if (!(flags & AUDCLNT_BUFFERFLAGS_SILENT)) {
                if (!silencePadding(framesWritten, beginning, writer, total, frames, tolerance)) {
                    return false;
                }
                writeTrue = writer.writeSamples(reinterpret_cast<const char*>(data), (frames * result->nBlockAlign));
                total += frames * result->nBlockAlign;
                framesWritten += frames;
            }

            hr = captureClient->ReleaseBuffer(frames);
            if (FAILED(hr))
            {
                std::cout << "ReleaseBuffer failed\n";
                return false;
            }

            if (!writeTrue) {
                return false;
            }

            hr = captureClient->GetNextPacketSize(&packetLength);
            if (FAILED(hr))
            {
                std::cout << "GetNextPacketSize failed\n";
                return false;
            }
        }
        if (!silencePadding(framesWritten, beginning, writer, total, 0, tolerance)) {
            return false;
        }

        std::this_thread::sleep_for(std::chrono::milliseconds(10));
    }
    if (!silencePadding(framesWritten, beginning, writer, total, 0, 0)) {
        return false;
    }

    hr = audioClient->Stop();
    if (FAILED(hr))
    {
        std::cout << "Audio client failed to stop\n";
        return false;
    }

    std::cout << total << "\n";
    return true;
}



captureFormat audioCapture::formatGetter() const {
    return format;
}

bool audioCapture::silencePadding(uint64_t& framesWritten, std::chrono::steady_clock::time_point beginning, wavWriter& writer, uint64_t& total, uint64_t incomingFrames, uint64_t threshold) {
    bool writeTrue = true;
    std::chrono::duration<double> elapsed = std::chrono::steady_clock::now() - beginning;
    uint64_t framesExpected = static_cast<uint64_t>(elapsed.count() * result->nSamplesPerSec);
    if (framesExpected < incomingFrames) {
        framesExpected = 0;
    }
    else {
        framesExpected -= incomingFrames;
    }
    if (framesWritten < framesExpected) {
        uint64_t framesBehind = framesExpected - framesWritten;
        if (framesBehind > threshold) {
            std::vector<char> padding(framesBehind * result->nBlockAlign);
            writeTrue = writer.writeSamples(padding.data(), framesBehind * result->nBlockAlign);
            if (!writeTrue) {
                return false;
            }
            framesWritten += framesBehind;
            total += framesBehind * result->nBlockAlign;
        }
    }
    return true;
}