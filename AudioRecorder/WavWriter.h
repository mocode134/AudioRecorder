#pragma once
#include <filesystem>
#include <cstdint>
#include <fstream>
enum class sampleFormat : uint16_t {
    PCM = 1,
    IEEE_FLOAT = 3,
    Unknown = 0
};
struct wavHeader {
    char riff[4] = { 'R','I','F','F' };
    uint32_t fileSize = 0;
    char wave[4] = { 'W','A','V','E' };

    char fmt[4] = { 'f','m','t',' ' };
    uint32_t fmtSize = 16;
    uint16_t audioFormat = 1;
    uint16_t numChannels;
    uint32_t sampleRate;
    uint32_t byteRate;
    uint16_t blockAlign;
    uint16_t bitsPerSample;

    char data[4] = { 'd','a','t','a' };
    uint32_t dataSize = 0;
};
static_assert(sizeof(wavHeader) == 44, "WAV header must be 44 bytes");
class wavWriter{
	public: 
		bool openFile(std::filesystem::path myPath,uint32_t sampleRate, uint16_t numChannels, uint16_t bitsPerSample, sampleFormat format );
		bool writeSamples(const char* audio, uint32_t chunkSize);
		void closeFile();
	private: 
		uint32_t size = 0;
        std::ofstream outFile;
        wavHeader header;
};

