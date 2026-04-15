#include "ColorConverter.h"
#include <iostream>

bool Qv2ColorConverter::convert(const Qv2Buffer2D& src, Qv2Buffer2D& dst) {
    if (src.getFormat() == FORMAT_NV12 && dst.getFormat() == FORMAT_RGB888) {
        return NV12ToRGB888(src, dst);
    } else if (src.getFormat() == FORMAT_NV21 && dst.getFormat() == FORMAT_RGB888) {
        return NV21ToRGB888(src, dst);
    } else if (src.getFormat() == FORMAT_YUV420P && dst.getFormat() == FORMAT_RGB888) {
        return YUV420PToRGB888(src, dst);
    } else if (src.getFormat() == FORMAT_RGB888 && dst.getFormat() == FORMAT_YUV420P) {
        return RGB888ToYUV420P(src, dst);
    } else if (src.getFormat() == FORMAT_RGB888 && dst.getFormat() == FORMAT_NV12) {
        return RGB888ToNV12(src, dst);
    } else if (src.getFormat() == FORMAT_RGBA8888 && dst.getFormat() == FORMAT_RGB888) {
        return RGBA8888ToRGB888(src, dst);
    } else if (src.getFormat() == FORMAT_RGB888 && dst.getFormat() == FORMAT_RGBA8888) {
        return RGB888ToRGBA8888(src, dst);
    }
    
    std::cerr << "Unsupported conversion format" << std::endl;
    return false;
}

// BT.709 conversion formulas (integer approximation)
// R = (298 * c + 459 * e + 128) >> 8
// G = (298 * c - 55 * d - 136 * e + 128) >> 8
// B = (298 * c + 541 * d + 128) >> 8
// where c = y - 16, d = u - 128, e = v - 128

bool Qv2ColorConverter::NV12ToRGB888(const Qv2Buffer2D& src, Qv2Buffer2D& dst) {
    uint32_t width = src.getWidth();
    uint32_t height = src.getHeight();
    uint8_t* yPtr = src.getAddr(PLANE_Y);
    uint8_t* uvPtr = src.getAddr(PLANE_UV);
    uint8_t* rgbPtr = dst.getAddr(PLANE_R);
    uint32_t yStride = src.getStride(PLANE_Y);
    uint32_t uvStride = src.getStride(PLANE_UV);
    uint32_t rgbStride = dst.getStride(PLANE_R);

    for (uint32_t j = 0; j < height; j++) {
        for (uint32_t i = 0; i < width; i++) {
            int y = yPtr[j * yStride + i];
            int u = uvPtr[(j / 2) * uvStride + (i / 2) * 2];
            int v = uvPtr[(j / 2) * uvStride + (i / 2) * 2 + 1];

            int c = y - 16;
            int d = u - 128;
            int e = v - 128;

            rgbPtr[j * rgbStride + i * 3 + 0] = clamp((298 * c + 459 * e + 128) >> 8);
            rgbPtr[j * rgbStride + i * 3 + 1] = clamp((298 * c - 55 * d - 136 * e + 128) >> 8);
            rgbPtr[j * rgbStride + i * 3 + 2] = clamp((298 * c + 541 * d + 128) >> 8);
        }
    }
    return true;
}

bool Qv2ColorConverter::NV21ToRGB888(const Qv2Buffer2D& src, Qv2Buffer2D& dst) {
    uint32_t width = src.getWidth();
    uint32_t height = src.getHeight();
    uint8_t* yPtr = src.getAddr(PLANE_Y);
    uint8_t* uvPtr = src.getAddr(PLANE_UV);
    uint8_t* rgbPtr = dst.getAddr(PLANE_R);
    uint32_t yStride = src.getStride(PLANE_Y);
    uint32_t uvStride = src.getStride(PLANE_UV);
    uint32_t rgbStride = dst.getStride(PLANE_R);

    for (uint32_t j = 0; j < height; j++) {
        for (uint32_t i = 0; i < width; i++) {
            int y = yPtr[j * yStride + i];
            int v = uvPtr[(j / 2) * uvStride + (i / 2) * 2]; // NV21: V is before U
            int u = uvPtr[(j / 2) * uvStride + (i / 2) * 2 + 1];

            int c = y - 16;
            int d = u - 128;
            int e = v - 128;

            rgbPtr[j * rgbStride + i * 3 + 0] = clamp((298 * c + 459 * e + 128) >> 8);
            rgbPtr[j * rgbStride + i * 3 + 1] = clamp((298 * c - 55 * d - 136 * e + 128) >> 8);
            rgbPtr[j * rgbStride + i * 3 + 2] = clamp((298 * c + 541 * d + 128) >> 8);
        }
    }
    return true;
}

bool Qv2ColorConverter::YUV420PToRGB888(const Qv2Buffer2D& src, Qv2Buffer2D& dst) {
    uint32_t width = src.getWidth();
    uint32_t height = src.getHeight();
    uint8_t* yPtr = src.getAddr(PLANE_Y);
    uint8_t* uPtr = src.getAddr(PLANE_U);
    uint8_t* vPtr = src.getAddr(PLANE_V);
    uint8_t* rgbPtr = dst.getAddr(PLANE_R);
    uint32_t yStride = src.getStride(PLANE_Y);
    uint32_t uStride = src.getStride(PLANE_U);
    uint32_t vStride = src.getStride(PLANE_V);
    uint32_t rgbStride = dst.getStride(PLANE_R);

    for (uint32_t j = 0; j < height; j++) {
        for (uint32_t i = 0; i < width; i++) {
            int y = yPtr[j * yStride + i];
            int u = uPtr[(j / 2) * uStride + (i / 2)];
            int v = vPtr[(j / 2) * vStride + (i / 2)];

            int c = y - 16;
            int d = u - 128;
            int e = v - 128;

            rgbPtr[j * rgbStride + i * 3 + 0] = clamp((298 * c + 459 * e + 128) >> 8);
            rgbPtr[j * rgbStride + i * 3 + 1] = clamp((298 * c - 55 * d - 136 * e + 128) >> 8);
            rgbPtr[j * rgbStride + i * 3 + 2] = clamp((298 * c + 541 * d + 128) >> 8);
        }
    }
    return true;
}

bool Qv2ColorConverter::RGB888ToYUV420P(const Qv2Buffer2D& src, Qv2Buffer2D& dst) {
    uint32_t width = src.getWidth();
    uint32_t height = src.getHeight();
    uint8_t* rgbPtr = src.getAddr(PLANE_R);
    uint8_t* yPtr = dst.getAddr(PLANE_Y);
    uint8_t* uPtr = dst.getAddr(PLANE_U);
    uint8_t* vPtr = dst.getAddr(PLANE_V);
    uint32_t rgbStride = src.getStride(PLANE_R);
    uint32_t yStride = dst.getStride(PLANE_Y);
    uint32_t uStride = dst.getStride(PLANE_U);
    uint32_t vStride = dst.getStride(PLANE_V);

    for (uint32_t j = 0; j < height; j++) {
        for (uint32_t i = 0; i < width; i++) {
            int r = rgbPtr[j * rgbStride + i * 3 + 0];
            int g = rgbPtr[j * rgbStride + i * 3 + 1];
            int b = rgbPtr[j * rgbStride + i * 3 + 2];

            yPtr[j * yStride + i] = clamp((47 * r + 157 * g + 16 * b + 128) >> 8) + 16;
            if (j % 2 == 0 && i % 2 == 0) {
                uPtr[(j / 2) * uStride + (i / 2)] = clamp((-26 * r - 87 * g + 112 * b + 128) >> 8) + 128;
                vPtr[(j / 2) * vStride + (i / 2)] = clamp((112 * r - 102 * g - 10 * b + 128) >> 8) + 128;
            }
        }
    }
    return true;
}

bool Qv2ColorConverter::RGB888ToNV12(const Qv2Buffer2D& src, Qv2Buffer2D& dst) {
    uint32_t width = src.getWidth();
    uint32_t height = src.getHeight();
    uint8_t* rgbPtr = src.getAddr(PLANE_R);
    uint8_t* yPtr = dst.getAddr(PLANE_Y);
    uint8_t* uvPtr = dst.getAddr(PLANE_UV);
    uint32_t rgbStride = src.getStride(PLANE_R);
    uint32_t yStride = dst.getStride(PLANE_Y);
    uint32_t uvStride = dst.getStride(PLANE_UV);

    for (uint32_t j = 0; j < height; j++) {
        for (uint32_t i = 0; i < width; i++) {
            int r = rgbPtr[j * rgbStride + i * 3 + 0];
            int g = rgbPtr[j * rgbStride + i * 3 + 1];
            int b = rgbPtr[j * rgbStride + i * 3 + 2];

            yPtr[j * yStride + i] = clamp((47 * r + 157 * g + 16 * b + 128) >> 8) + 16;
            if (j % 2 == 0 && i % 2 == 0) {
                uvPtr[(j / 2) * uvStride + (i / 2) * 2] = clamp((-26 * r - 87 * g + 112 * b + 128) >> 8) + 128;
                uvPtr[(j / 2) * uvStride + (i / 2) * 2 + 1] = clamp((112 * r - 102 * g - 10 * b + 128) >> 8) + 128;
            }
        }
    }
    return true;
}

bool Qv2ColorConverter::RGBA8888ToRGB888(const Qv2Buffer2D& src, Qv2Buffer2D& dst) {
    uint32_t width = src.getWidth();
    uint32_t height = src.getHeight();
    uint8_t* rgbaPtr = src.getAddr(PLANE_R);
    uint8_t* rgbPtr = dst.getAddr(PLANE_R);
    uint32_t rgbaStride = src.getStride(PLANE_R);
    uint32_t rgbStride = dst.getStride(PLANE_R);

    for (uint32_t j = 0; j < height; j++) {
        for (uint32_t i = 0; i < width; i++) {
            rgbPtr[j * rgbStride + i * 3 + 0] = rgbaPtr[j * rgbaStride + i * 4 + 0];
            rgbPtr[j * rgbStride + i * 3 + 1] = rgbaPtr[j * rgbaStride + i * 4 + 1];
            rgbPtr[j * rgbStride + i * 3 + 2] = rgbaPtr[j * rgbaStride + i * 4 + 2];
        }
    }
    return true;
}

bool Qv2ColorConverter::RGB888ToRGBA8888(const Qv2Buffer2D& src, Qv2Buffer2D& dst) {
    uint32_t width = src.getWidth();
    uint32_t height = src.getHeight();
    uint8_t* rgbPtr = src.getAddr(PLANE_R);
    uint8_t* rgbaPtr = dst.getAddr(PLANE_R);
    uint32_t rgbStride = src.getStride(PLANE_R);
    uint32_t rgbaStride = dst.getStride(PLANE_R);

    for (uint32_t j = 0; j < height; j++) {
        for (uint32_t i = 0; i < width; i++) {
            rgbaPtr[j * rgbaStride + i * 4 + 0] = rgbPtr[j * rgbStride + i * 3 + 0];
            rgbaPtr[j * rgbaStride + i * 4 + 1] = rgbPtr[j * rgbStride + i * 3 + 1];
            rgbaPtr[j * rgbaStride + i * 4 + 2] = rgbPtr[j * rgbStride + i * 3 + 2];
            rgbaPtr[j * rgbaStride + i * 4 + 3] = 255; // Fully opaque
        }
    }
    return true;
}
