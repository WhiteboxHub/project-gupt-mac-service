#pragma once

#include "compression_settings.hpp"
#include <VideoToolbox/VideoToolbox.h>
#include <CoreMedia/CoreMedia.h>
#include <CoreVideo/CoreVideo.h>
#include <functional>
#include <vector>

namespace gupt {
namespace codec {

struct EncodedFrame {
    std::vector<uint8_t> data;
    uint64_t timestamp;
    bool is_keyframe;
    int width;
    int height;
};

using EncodedFrameCallback = std::function<void(const EncodedFrame& frame)>;

class VideoEncoder {
public:
    VideoEncoder();
    ~VideoEncoder();

    // Initialize encoder
    bool initialize(const CompressionSettings& settings);

    // Encode a frame
    bool encodeFrame(CVPixelBufferRef pixel_buffer, uint64_t timestamp);

    // Set encoded frame callback
    void setCallback(EncodedFrameCallback callback) { callback_ = callback; }

    // Force keyframe on next encode
    void forceKeyframe();

    // Update bitrate
    void setBitrate(int bitrate);

    // Shutdown encoder
    void shutdown();

private:
    VTCompressionSessionRef session_;
    CompressionSettings settings_;
    EncodedFrameCallback callback_;
    int frame_count_;

    static void compressionOutputCallback(
        void *outputCallbackRefCon,
        void *sourceFrameRefCon,
        OSStatus status,
        VTEncodeInfoFlags infoFlags,
        CMSampleBufferRef sampleBuffer);

    void handleEncodedFrame(CMSampleBufferRef sampleBuffer);
};

} // namespace codec
} // namespace gupt
