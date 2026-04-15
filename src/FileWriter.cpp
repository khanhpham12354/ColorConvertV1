#include "FileWriter.h"
#include <iostream>

bool Qv2FileWriter::writeFrame(const std::string& filePath, const Qv2Buffer2D& buffer, bool append) {
    std::ofstream file(filePath, std::ios::binary | (append ? std::ios::app : std::ios::trunc));
    if (!file.is_open()) {
        std::cerr << "Could not open file for writing: " << filePath << std::endl;
        return false;
    }

    for (uint32_t i = 0; i < buffer.getNumPlanes(); ++i) {
        uint8_t* addr = buffer.getAddr(i);
        uint32_t stride = buffer.getStride(i);
        uint32_t height = buffer.getHeight();
        uint32_t width = buffer.getWidth();

        // Adjust dimensions for YUV formats
        if (buffer.getFormat() == FORMAT_YUV420P || buffer.getFormat() == FORMAT_NV12 || buffer.getFormat() == FORMAT_NV21) {
            if (i > 0) { // Chroma planes
                height /= 2;
                if (buffer.getFormat() == FORMAT_YUV420P) width /= 2;
            }
        } else if (buffer.getFormat() == FORMAT_YUV422P) {
            if (i > 0) width /= 2;
        }

        uint32_t bytesPerRow = width;
        if (buffer.getFormat() == FORMAT_NV12 || buffer.getFormat() == FORMAT_NV21) {
             if (i == 1) bytesPerRow = width; // UV interleaved
        } else if (buffer.getFormat() == FORMAT_RGB888) {
            bytesPerRow = width * 3;
        } else if (buffer.getFormat() == FORMAT_RGBA8888) {
            bytesPerRow = width * 4;
        }
        
        // 10-bit P010 uses 2 bytes per component
        if (buffer.getFormat() == FORMAT_P010) {
            bytesPerRow *= 2;
        }

        for (uint32_t y = 0; y < height; ++y) {
            file.write(reinterpret_cast<const char*>(addr + y * stride), bytesPerRow);
        }
    }

    file.close();
    return true;
}

uint32_t Qv2FileWriter::getFrameSize(const Qv2Buffer2D& buffer) {
    uint32_t w = buffer.getWidth();
    uint32_t h = buffer.getHeight();
    
    switch (buffer.getFormat()) {
        case FORMAT_YUV420P:
        case FORMAT_NV12:
        case FORMAT_NV21:
            return w * h * 3 / 2;
        case FORMAT_YUV422P:
            return w * h * 2;
        case FORMAT_YUV444:
        case FORMAT_RGB888:
            return w * h * 3;
        case FORMAT_RGBA8888:
            return w * h * 4;
        case FORMAT_P010:
            return w * h * 3;
        default:
            return 0;
    }
}
