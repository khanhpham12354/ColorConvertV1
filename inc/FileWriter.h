#ifndef FILE_WRITER_H
#define FILE_WRITER_H

#include "Colors.h"
#include <string>
#include <fstream>

class Qv2FileWriter {
public:
    static bool writeFrame(const std::string& filePath, const Qv2Buffer2D& buffer, bool append = false);

private:
    static uint32_t getFrameSize(const Qv2Buffer2D& buffer);
};

#endif // FILE_WRITER_H
