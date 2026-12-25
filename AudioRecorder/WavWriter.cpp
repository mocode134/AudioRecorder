#include "WavWriter.h"
#include <fstream>


bool wavWriter::openFile(std::filesystem::path myPath,const wavHeader& header) {
	outFile.open(myPath, std::ios::binary);
	if (!outFile.is_open()) {
		return false;
	} 
	outFile.write(reinterpret_cast<const char*>(&header), sizeof(header));
	if (outFile.fail()) {
		return false;
	}
	return true;
}