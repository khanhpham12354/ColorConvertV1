#ifndef COLOR_CONVERTER_H
#define COLOR_CONVERTER_H

#include "Colors.h"

class Qv2ColorConverter {
public:
    static bool convert(const Qv2Buffer2D& src, Qv2Buffer2D& dst);

private:
    // BT.709 conversions
    static bool YUV420PToRGB888(const Qv2Buffer2D& src, Qv2Buffer2D& dst);
    static bool NV12ToRGB888(const Qv2Buffer2D& src, Qv2Buffer2D& dst);
    static bool NV21ToRGB888(const Qv2Buffer2D& src, Qv2Buffer2D& dst);
    static bool RGB888ToYUV420P(const Qv2Buffer2D& src, Qv2Buffer2D& dst);
    static bool RGB888ToNV12(const Qv2Buffer2D& src, Qv2Buffer2D& dst);
    static bool RGBA8888ToRGB888(const Qv2Buffer2D& src, Qv2Buffer2D& dst);
    static bool RGB888ToRGBA8888(const Qv2Buffer2D& src, Qv2Buffer2D& dst);

    static inline uint8_t clamp(int val) {
        return (uint8_t)(val < 0 ? 0 : (val > 255 ? 255 : val));
    }
};

#endif // COLOR_CONVERTER_H
