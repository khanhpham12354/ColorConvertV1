#include "FileReader.h"
#include <iostream>

bool Qv2FileReader::readFrame(const std::string& filePath, Qv2Buffer2D& buffer, uint32_t frameIndex) {
    std::ifstream file(filePath, std::ios::binary);
    if (!file.is_open()) {
        std::cerr << "Could not open file: " << filePath << std::endl;
        return false;
    }

    uint32_t frameSize = getFrameSize(buffer);
    file.seekg(frameIndex * frameSize, std::ios::beg);

    for (uint32_t i = 0; i < buffer.getNumPlanes(); ++i) {
        uint8_t* addr = buffer.getAddr(i);
        uint32_t stride = buffer.getStride(i);
        uint32_t height = buffer.getHeight();
        uint32_t width = buffer.getWidth();

        // Adjust height/width for chroma planes in YUV420
        if (buffer.getFormat() == FORMAT_YUV420P || buffer.getFormat() == FORMAT_NV12 || buffer.getFormat() == FORMAT_NV21) {
            if (i > 0) { // Chroma planes
                height /= 2;
                if (buffer.getFormat() == FORMAT_YUV420P) width /= 2;
            }
        } else if (buffer.getFormat() == FORMAT_YUV422P) {
            if (i > 0) width /= 2;
        }

        uint32_t bytesPerRow = width; // Assuming 8-bit for now
        if (buffer.getFormat() == FORMAT_NV12 || buffer.getFormat() == FORMAT_NV21) {
             if (i == 1) bytesPerRow = width; // UV interleaved
        }
        
        // P010 is 10-bit in 16-bit, so 2 bytes per pixel
        if (buffer.getFormat() == FORMAT_P010) {
            bytesPerRow *= 2;
        }

        for (uint32_t y = 0; y < height; ++y) {
            file.read(reinterpret_cast<char*>(addr + y * stride), bytesPerRow);
        }
    }

    file.close();
    return true;
}

uint32_t Qv2FileReader::getFrameSize(const Qv2Buffer2D& buffer) {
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
            return w * h * 3;
        case FORMAT_RGB888:
            return w * h * 3;
        case FORMAT_RGBA8888:
            return w * h * 4;
        case FORMAT_P010:
            return w * h * 3; // Y (2 bytes per pixel) + UV (2 bytes per pixel, 1/2 height) = 2 + 1 = 3
        default:
            return 0;
    }
}
