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
    
    if (!w.openFile("loopback.wav", 48000, 2, 32, sampleFormat::IEEE_FLOAT)){
        std::cout << "Failed to open file\n";
        return 1;
    }

    a.record(w,5);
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
