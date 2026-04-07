#import "gupt/codec/video_decoder.hpp"
#import "gupt/common/logger.hpp"

namespace gupt {
namespace codec {

VideoDecoder::VideoDecoder()
    : session_(nullptr)
    , format_desc_(nullptr) {
}

VideoDecoder::~VideoDecoder() {
    shutdown();
}

bool VideoDecoder::initialize(int width, int height) {
    LOG_INFO("Initializing video decoder: " << width << "x" << height);

    // Format description will be created when first frame arrives
    return true;
}

bool VideoDecoder::decodeFrame(const uint8_t* data, size_t size,
                               uint64_t timestamp, bool is_keyframe) {
    // Create format description on first frame
    if (!format_desc_) {
        if (!createFormatDescription(data, size)) {
            LOG_ERROR("Failed to create format description");
            return false;
        }
    }

    // Create decompression session if needed
    if (!session_) {
        NSDictionary *attributes = @{
            (__bridge NSString *)kCVPixelBufferPixelFormatTypeKey: @(kCVPixelFormatType_32BGRA),
            (__bridge NSString *)kCVPixelBufferIOSurfacePropertiesKey: @{}
        };

        VTDecompressionOutputCallbackRecord callback;
        callback.decompressionOutputCallback = &VideoDecoder::decompressionOutputCallback;
        callback.decompressionOutputRefCon = this;

        OSStatus status = VTDecompressionSessionCreate(
            kCFAllocatorDefault,
            format_desc_,
            nullptr,
            (__bridge CFDictionaryRef)attributes,
            &callback,
            &session_
        );

        if (status != noErr) {
            LOG_ERROR("Failed to create decompression session: " << status);
            return false;
        }
    }

    // Create block buffer
    CMBlockBufferRef blockBuffer;
    OSStatus status = CMBlockBufferCreateWithMemoryBlock(
        kCFAllocatorDefault,
        nullptr,
        size,
        kCFAllocatorDefault,
        nullptr,
        0,
        size,
        0,
        &blockBuffer
    );

    if (status != noErr) {
        LOG_ERROR("Failed to create block buffer: " << status);
        return false;
    }

    status = CMBlockBufferReplaceDataBytes(data, blockBuffer, 0, size);
    if (status != noErr) {
        CFRelease(blockBuffer);
        return false;
    }

    // Create sample buffer
    CMSampleBufferRef sampleBuffer;
    status = CMSampleBufferCreate(
        kCFAllocatorDefault,
        blockBuffer,
        true,
        nullptr,
        nullptr,
        format_desc_,
        1,
        0,
        nullptr,
        0,
        nullptr,
        &sampleBuffer
    );

    CFRelease(blockBuffer);

    if (status != noErr) {
        LOG_ERROR("Failed to create sample buffer: " << status);
        return false;
    }

    // Decode
    VTDecodeFrameFlags flags = 0;
    VTDecodeInfoFlags infoFlags;

    status = VTDecompressionSessionDecodeFrame(
        session_,
        sampleBuffer,
        flags,
        (void*)(intptr_t)timestamp,
        &infoFlags
    );

    CFRelease(sampleBuffer);

    if (status != noErr) {
        LOG_ERROR("Failed to decode frame: " << status);
        return false;
    }

    return true;
}

void VideoDecoder::shutdown() {
    if (session_) {
        VTDecompressionSessionWaitForAsynchronousFrames(session_);
        VTDecompressionSessionInvalidate(session_);
        CFRelease(session_);
        session_ = nullptr;
    }

    if (format_desc_) {
        CFRelease(format_desc_);
        format_desc_ = nullptr;
    }

    LOG_INFO("Video decoder shutdown");
}

void VideoDecoder::decompressionOutputCallback(
    void *decompressionOutputRefCon,
    void *sourceFrameRefCon,
    OSStatus status,
    VTDecodeInfoFlags infoFlags,
    CVImageBufferRef imageBuffer,
    CMTime presentationTimeStamp,
    CMTime presentationDuration) {

    if (status != noErr) {
        LOG_ERROR("Decompression callback error: " << status);
        return;
    }

    auto *decoder = static_cast<VideoDecoder*>(decompressionOutputRefCon);
    uint64_t timestamp = (uint64_t)(intptr_t)sourceFrameRefCon;

    decoder->handleDecodedFrame((CVPixelBufferRef)imageBuffer, timestamp);
}

void VideoDecoder::handleDecodedFrame(CVPixelBufferRef pixel_buffer, uint64_t timestamp) {
    if (callback_ && pixel_buffer) {
        callback_(pixel_buffer, timestamp);
    }
}

bool VideoDecoder::createFormatDescription(const uint8_t* data, size_t size) {
    // Parse H.264 bitstream to extract SPS/PPS
    // Simplified: assumes data starts with SPS/PPS NAL units

    // This is a simplified implementation
    // In production, you'd need to properly parse the H.264 bitstream

    const uint8_t *sps = data;
    size_t sps_size = size / 2;  // Simplified
    const uint8_t *pps = data + sps_size;
    size_t pps_size = size - sps_size;

    const uint8_t *parameterSetPointers[2] = {sps, pps};
    size_t parameterSetSizes[2] = {sps_size, pps_size};

    OSStatus status = CMVideoFormatDescriptionCreateFromH264ParameterSets(
        kCFAllocatorDefault,
        2,
        parameterSetPointers,
        parameterSetSizes,
        4,
        &format_desc_
    );

    if (status != noErr) {
        LOG_ERROR("Failed to create format description from H.264 parameter sets");
        return false;
    }

    LOG_INFO("Format description created successfully");
    return true;
}

} // namespace codec
} // namespace gupt
