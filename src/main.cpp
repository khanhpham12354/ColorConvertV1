#include <iostream>
#include <vector>
#include "Colors.h"
#include "ColorConverter.h"
#include "FileReader.h"
#include "FileWriter.h"

int main() {
    // Configuration - Đảm bảo khớp với độ phân giải của file input
    uint32_t width = 3840; 
    uint32_t height = 2160;
    
    // Đường dẫn file (điều chỉnh tùy theo nơi bạn chạy binary)
    std::string testDir = "../test_frames/";
    
    std::cout << "--- Starting Extended Color Conversion (BT.709) ---" << std::endl;

    // --- 1. NV12 to RGB888 ---
    Qv2Buffer2D nv12Buf(width, height, FORMAT_NV12, 8);
    std::vector<uint8_t> nv12Data(width * height * 3 / 2);
    nv12Buf.setPlane(PLANE_Y, nv12Data.data(), width, height);
    nv12Buf.setPlane(PLANE_UV, nv12Data.data() + width * height, width, height / 2);

    if (Qv2FileReader::readFrame(testDir + "frame_nv12.yuv", nv12Buf, 0)) {
        Qv2Buffer2D rgbBuf(width, height, FORMAT_RGB888, 8);
        std::vector<uint8_t> rgbData(width * height * 3);
        rgbBuf.setPlane(PLANE_R, rgbData.data(), width * 3, height);

        if (Qv2ColorConverter::convert(nv12Buf, rgbBuf)) {
            std::cout << "[Success] NV12 -> RGB888" << std::endl;
            Qv2FileWriter::writeFrame(testDir + "out_nv12_to_rgb.rgb", rgbBuf);

            // --- 2. RGB888 to RGBA8888 ---
            Qv2Buffer2D rgbaBuf(width, height, FORMAT_RGBA8888, 8);
            std::vector<uint8_t> rgbaData(width * height * 4);
            rgbaBuf.setPlane(PLANE_R, rgbaData.data(), width * 4, height);

            if (Qv2ColorConverter::convert(rgbBuf, rgbaBuf)) {
                std::cout << "[Success] RGB888 -> RGBA8888" << std::endl;
                Qv2FileWriter::writeFrame(testDir + "out_rgb_to_rgba.rgba", rgbaBuf);

                // --- 3. RGBA8888 to RGB888 ---
                Qv2Buffer2D rgbBackBuf(width, height, FORMAT_RGB888, 8);
                std::vector<uint8_t> rgbBackData(width * height * 3);
                rgbBackBuf.setPlane(PLANE_R, rgbBackData.data(), width * 3, height);
                
                if (Qv2ColorConverter::convert(rgbaBuf, rgbBackBuf)) {
                    std::cout << "[Success] RGBA8888 -> RGB888" << std::endl;
                }
            }
        }
    }

    // --- 4. NV21 to RGB888 ---
    Qv2Buffer2D nv21Buf(width, height, FORMAT_NV21, 8);
    std::vector<uint8_t> nv21Data(width * height * 3 / 2);
    nv21Buf.setPlane(PLANE_Y, nv21Data.data(), width, height);
    nv21Buf.setPlane(PLANE_UV, nv21Data.data() + width * height, width, height / 2);

    if (Qv2FileReader::readFrame(testDir + "frame_nv21.yuv", nv21Buf, 0)) {
        Qv2Buffer2D rgbFromNv21(width, height, FORMAT_RGB888, 8);
        std::vector<uint8_t> rgbNv21Data(width * height * 3);
        rgbFromNv21.setPlane(PLANE_R, rgbNv21Data.data(), width * 3, height);

        if (Qv2ColorConverter::convert(nv21Buf, rgbFromNv21)) {
            std::cout << "[Success] NV21 -> RGB888" << std::endl;
            Qv2FileWriter::writeFrame(testDir + "out_nv21_to_rgb.rgb", rgbFromNv21);
        }
    }

    // --- 5. RGB888 to NV12 ---
    // Giả sử lấy rgbBuf từ bước 1
    Qv2Buffer2D rgbSrc(width, height, FORMAT_RGB888, 8);
    std::vector<uint8_t> rgbSrcData(width * height * 3);
    rgbSrc.setPlane(PLANE_R, rgbSrcData.data(), width * 3, height);
    
    if (Qv2FileReader::readFrame(testDir + "frame_rgb888.rgb", rgbSrc, 0)) {
        Qv2Buffer2D nv12Out(width, height, FORMAT_NV12, 8);
        std::vector<uint8_t> nv12OutData(width * height * 3 / 2);
        nv12Out.setPlane(PLANE_Y, nv12OutData.data(), width, height);
        nv12Out.setPlane(PLANE_UV, nv12OutData.data() + width * height, width, height / 2);

        if (Qv2ColorConverter::convert(rgbSrc, nv12Out)) {
            std::cout << "[Success] RGB888 -> NV12" << std::endl;
            Qv2FileWriter::writeFrame(testDir + "out_rgb_to_nv12.yuv", nv12Out);
        }
    }

    std::cout << "--- All conversions completed ---" << std::endl;

    return 0;
}
