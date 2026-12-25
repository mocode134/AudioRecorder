#include "WavWriter.h"
#include <fstream>


bool wavWriter::openFile(std::filesystem::path myPath, uint32_t sampleRate, uint16_t numChannels, uint16_t bitsPerSample) {
	outFile.open(myPath, std::ios::binary);
	size = 0;
	if (!outFile.is_open()) {
		return false;
	} 
	header.sampleRate = sampleRate;
	header.numChannels = numChannels;
	header.bitsPerSample = bitsPerSample;
	header.blockAlign = (bitsPerSample/8) * numChannels;
	header.byteRate = sampleRate * header.blockAlign;
	outFile.write(reinterpret_cast<const char*>(&header), sizeof(header));
	if (outFile.fail()) {
		outFile.close();
		return false;
	}
	return true;
}

bool wavWriter::writeSamples(const char* audio, uint32_t chunkSize) {
	outFile.write(audio, chunkSize);
	if (outFile.fail()) {
		outFile.close();
		return false;
	}
	size += chunkSize;
	return true;
}