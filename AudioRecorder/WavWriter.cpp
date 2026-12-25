#include "WavWriter.h"
#include <fstream>


bool wavWriter::openFile(std::filesystem::path myPath,const wavHeader& header) {
	outFile.open(myPath, std::ios::binary);
	if (!outFile.is_open()) {
		return false;
	} 
	outFile.write()
}