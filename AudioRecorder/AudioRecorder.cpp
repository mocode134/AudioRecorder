// AudioRecorder.cpp : This file contains the 'main' function. Program execution begins and ends there.
//
#include <Windows.h>
#include <objbase.h>
#include <iostream>
#include "WavWriter.h"
#include "AudioCapture.h"
#include <vector>
#include <cmath>
#include <cstdint>
#include <thread>
#include <chrono>
int main()
{

    AudioCapture a;
    wavWriter w;


    if (!a.initialize())
    {
        std::cout << "Failed to initialize capture\n";
        return 1;
    }

    if (!a.start())
    {
        std::cout << "Failed to start capture\n";
        return 1;
    }

    std::this_thread::sleep_for(std::chrono::milliseconds(100));

    a.readOnePacket();
    w.openFile("beep.wav", 48000, 2, 16, sampleFormat::PCM);
    std::vector<int16_t> samples;
    samples.resize(48000 * 2);

    const double frequency = 440.0;
    const double amplitude = 32767.0;
    const double sampleRate = 48000.0;

    for (int i = 0; i < 48000; i++)
    {
        double t = static_cast<double>(i) / sampleRate;

        int16_t sample = static_cast<int16_t>(
            amplitude * std::sin(2.0 * 3.141592653589793 * frequency * t)
            );

        samples[i * 2] = sample;
        samples[i * 2 + 1] = sample;
    }

    w.writeSamples(
        reinterpret_cast<const char*>(samples.data()),
        samples.size() * sizeof(int16_t)
    );

    w.closeFile();

}

// Run program: Ctrl + F5 or Debug > Start Without Debugging menu
// Debug program: F5 or Debug > Start Debugging menu

// Tips for Getting Started: 
//   1. Use the Solution Explorer window to add/manage files
//   2. Use the Team Explorer window to connect to source control
//   3. Use the Output window to see build output and other messages
//   4. Use the Error List window to view errors
//   5. Go to Project > Add New Item to create new code files, or Project > Add Existing Item to add existing code files to the project
//   6. In the future, to open this project again, go to File > Open > Project and select the .sln file
