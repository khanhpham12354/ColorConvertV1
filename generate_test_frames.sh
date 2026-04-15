#!/bin/bash

# Đường dẫn video đầu vào
INPUT_FILE="tests/hdr-pq-model.mp4"
OUTPUT_DIR="test_frames"

# Tạo thư mục đầu ra nếu chưa có
mkdir -p $OUTPUT_DIR

# 1. Tự động lấy độ phân giải của video gốc
WIDTH=$(ffprobe -v error -select_streams v:0 -show_entries stream=width -of default=noprint_wrappers=1:nokey=1 $INPUT_FILE)
HEIGHT=$(ffprobe -v error -select_streams v:0 -show_entries stream=height -of default=noprint_wrappers=1:nokey=1 $INPUT_FILE)

echo "--------------------------------------------------"
echo "Phát hiện video: $WIDTH x $HEIGHT"
echo "Bắt đầu trích xuất frame đầu tiên cho các định dạng..."
echo "--------------------------------------------------"

# Hàm helper để chạy ffmpeg
# $1: Tên định dạng, $2: FFmpeg pix_fmt, $3: Phần mở rộng file
extract() {
    local name=$1
    local pix_fmt=$2
    local ext=$3
    echo "-> Đang tạo: frame_$name.$ext"
    # -frames:v 1 lấy frame đầu tiên
    ffmpeg -i "$INPUT_FILE" -frames:v 1 -pix_fmt "$pix_fmt" "$OUTPUT_DIR/frame_$name.$ext" -y -loglevel error
}

# --- Trích xuất theo Qv2ColorFormat ---

# FORMAT_RGB888
extract "rgb888" "rgb24" "rgb"

# FORMAT_RGBA8888
extract "rgba8888" "rgba" "rgba"

# FORMAT_RGBA1010102 (Ánh xạ sang x2rgb10le trong FFmpeg)
extract "rgba1010102" "x2rgb10le" "raw"

# FORMAT_YUV420P
extract "yuv420p" "yuv420p" "yuv"

# FORMAT_YUV422P
extract "yuv422p" "yuv422p" "yuv"

# FORMAT_YUV444
extract "yuv444" "yuv444p" "yuv"

# FORMAT_P010 (10-bit YUV 4:2:0)
extract "p010" "p010le" "yuv"

# FORMAT_NV12
extract "nv12" "nv12" "yuv"

# FORMAT_NV21
extract "nv21" "nv21" "yuv"

echo "--------------------------------------------------"
echo "Xong! Tất cả các file raw đã nằm trong thư mục: $OUTPUT_DIR"
echo "Để xem các file này bằng ffplay, hãy sử dụng thông số: -video_size ${WIDTH}x${HEIGHT}"
echo "--------------------------------------------------"
