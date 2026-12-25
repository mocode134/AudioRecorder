#pragma once
#include <filesystem>
#include <cstdint>
#include <fstream>
struct wavHeader {
    char riff[4];
    uint32_t fileSize = 0;
    char wave[4];

    char fmt[4];
    uint32_t fmtSize = 16;
    uint16_t audioFormat = 1;
    uint16_t numChannels;
    uint32_t sampleRate;
    uint32_t byteRate;
    uint16_t blockAlign;
    uint16_t bitsPerSample;

    char data[4];
    uint32_t dataSize = 0;
};
static_assert(sizeof(wavHeader) == 44, "WAV header must be 44 bytes");
class wavWriter{
	public: 
		bool openFile(std::filesystem::path myPath,const wavHeader& header);
		void writeSamples();
		void closeFile();
	private: 
		int size;
        std::ofstream outFile;
};

