#ifndef FILE_READER_H
#define FILE_READER_H

#include "Colors.h"
#include <string>
#include <fstream>

class Qv2FileReader {
public:
    static bool readFrame(const std::string& filePath, Qv2Buffer2D& buffer, uint32_t frameIndex = 0);
    static uint32_t getFrameSize(const Qv2Buffer2D& buffer);

private:
    static uint32_t calculatePlaneSize(uint32_t format, uint32_t width, uint32_t height, uint32_t planeIndex);
};

#endif // FILE_READER_H
