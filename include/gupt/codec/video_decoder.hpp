#pragma once

#include <VideoToolbox/VideoToolbox.h>
#include <CoreMedia/CoreMedia.h>
#include <CoreVideo/CoreVideo.h>
#include <functional>
#include <vector>

namespace gupt {
namespace codec {

using DecodedFrameCallback = std::function<void(CVPixelBufferRef pixel_buffer, uint64_t timestamp)>;

class VideoDecoder {
public:
    VideoDecoder();
    ~VideoDecoder();

    // Initialize decoder
    bool initialize(int width, int height);

    // Decode a frame
    bool decodeFrame(const uint8_t* data, size_t size, uint64_t timestamp, bool is_keyframe);

    // Set decoded frame callback
    void setCallback(DecodedFrameCallback callback) { callback_ = callback; }

    // Shutdown decoder
    void shutdown();

private:
    VTDecompressionSessionRef session_;
    CMVideoFormatDescriptionRef format_desc_;
    DecodedFrameCallback callback_;

    static void decompressionOutputCallback(
        void *decompressionOutputRefCon,
        void *sourceFrameRefCon,
        OSStatus status,
        VTDecodeInfoFlags infoFlags,
        CVImageBufferRef imageBuffer,
        CMTime presentationTimeStamp,
        CMTime presentationDuration);

    void handleDecodedFrame(CVPixelBufferRef pixel_buffer, uint64_t timestamp);

    bool createFormatDescription(const uint8_t* data, size_t size);
};

} // namespace codec
} // namespace gupt
