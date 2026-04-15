#ifndef COLORS_H
#define COLORS_H

#include <cstdint>

enum Qv2NumPlane : uint32_t {
    PLANE_Y = 0,
    PLANE_U = 1,
    PLANE_V = 2,
    PLANE_R = 0,
    PLANE_G = 1,
    PLANE_B = 2,
    PLANE_A = 3,
    PLANE_UV = 1,
    MAX_NUM_PLANES = 4,
};

enum Qv2ColorFormat : uint32_t {
    FORMAT_UNKNOWN = 0,
    FORMAT_RGB888,
    FORMAT_RGBA8888,
    FORMAT_RGBA1010102,
    FORMAT_YUV420P,
    FORMAT_YUV422P,
    FORMAT_YUV444,
    FORMAT_P010,
    FORMAT_NV12,
    FORMAT_NV21,
};

class Qv2Buffer2D {
public:
    Qv2Buffer2D(uint32_t width, uint32_t height, uint32_t format, uint32_t bitDepth)
            : mWidth(width), mHeight(height), mFormat(format), mBitDepth(bitDepth), mNumPlanes(0) {
        for (uint32_t i = 0; i < MAX_NUM_PLANES; ++i) {
            mAddr[i] = nullptr;
            mStride[i] = 0;
            mElevation[i] = 0;
        }
    }

    uint32_t getWidth() const { return mWidth; }
    uint32_t getHeight() const { return mHeight; }
    uint32_t getBitDepth() const { return mBitDepth; }
    uint32_t getFormat() const { return mFormat; }
    uint32_t getNumPlanes() const { return mNumPlanes; }

    uint8_t* getAddr(uint32_t index) const { return (index < MAX_NUM_PLANES) ? mAddr[index] : nullptr; }
    uint32_t getStride(uint32_t index) const { return (index < MAX_NUM_PLANES) ? mStride[index] : 0; }
    uint32_t getElevation(uint32_t index) const { return (index < MAX_NUM_PLANES) ? mElevation[index] : 0; }

    void setPlane(uint32_t index, uint8_t* addr, uint32_t stride, uint32_t elevation) {
        if (index < MAX_NUM_PLANES) {
            mAddr[index] = addr;
            mStride[index] = stride;
            mElevation[index] = elevation;
            if (index >= mNumPlanes) {
                mNumPlanes = index + 1;
            }
        }
    }

private:
    uint32_t mWidth;
    uint32_t mHeight;
    uint32_t mBitDepth;
    uint32_t mStride[MAX_NUM_PLANES];
    uint32_t mElevation[MAX_NUM_PLANES];
    uint32_t mFormat;
    uint32_t mNumPlanes;
    uint8_t* mAddr[MAX_NUM_PLANES];
};

#endif // COLORS_H
