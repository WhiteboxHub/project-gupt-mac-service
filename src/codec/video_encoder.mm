#import "gupt/codec/video_encoder.hpp"
#import "gupt/common/logger.hpp"
#import <Foundation/Foundation.h>

namespace gupt {
namespace codec {

VideoEncoder::VideoEncoder()
    : session_(nullptr)
    , frame_count_(0) {
}

VideoEncoder::~VideoEncoder() {
    shutdown();
}

bool VideoEncoder::initialize(const CompressionSettings& settings) {
    settings_ = settings;

    LOG_INFO("Initializing video encoder: " << settings_.width << "x"
             << settings_.height << " @ " << settings_.fps << " fps, "
             << settings_.bitrate << " bps");

    // Create compression session
    NSDictionary *encoderSpec = @{
        (__bridge NSString *)kVTVideoEncoderSpecification_EnableHardwareAcceleratedVideoEncoder: @YES
    };

    OSStatus status = VTCompressionSessionCreate(
        kCFAllocatorDefault,
        settings_.width,
        settings_.height,
        kCMVideoCodecType_H264,
        (__bridge CFDictionaryRef)encoderSpec,
        nullptr,
        nullptr,
        &VideoEncoder::compressionOutputCallback,
        this,
        &session_
    );

    if (status != noErr) {
        LOG_ERROR("Failed to create compression session: " << status);
        return false;
    }

    // Set properties
    VTSessionSetProperty(session_,
        kVTCompressionPropertyKey_RealTime,
        kCFBooleanTrue);

    VTSessionSetProperty(session_,
        kVTCompressionPropertyKey_ProfileLevel,
        kVTProfileLevel_H264_Main_AutoLevel);

    int bitrate = settings_.bitrate;
    CFNumberRef bitrateNum = CFNumberCreate(kCFAllocatorDefault, kCFNumberIntType, &bitrate);
    VTSessionSetProperty(session_,
        kVTCompressionPropertyKey_AverageBitRate,
        bitrateNum);
    CFRelease(bitrateNum);

    int keyframe_interval = settings_.keyframe_interval;
    CFNumberRef keyframeNum = CFNumberCreate(kCFAllocatorDefault, kCFNumberIntType, &keyframe_interval);
    VTSessionSetProperty(session_,
        kVTCompressionPropertyKey_MaxKeyFrameInterval,
        keyframeNum);
    CFRelease(keyframeNum);

    VTSessionSetProperty(session_,
        kVTCompressionPropertyKey_AllowFrameReordering,
        kCFBooleanFalse);

    // Prepare to encode
    status = VTCompressionSessionPrepareToEncodeFrames(session_);
    if (status != noErr) {
        LOG_ERROR("Failed to prepare encoder: " << status);
        CFRelease(session_);
        session_ = nullptr;
        return false;
    }

    LOG_INFO("Video encoder initialized successfully");
    return true;
}

bool VideoEncoder::encodeFrame(CVPixelBufferRef pixel_buffer, uint64_t timestamp) {
    if (!session_) {
        LOG_ERROR("Encoder not initialized");
        return false;
    }

    CMTime presentationTime = CMTimeMake(timestamp, 1000000); // microseconds

    VTEncodeInfoFlags flags;
    OSStatus status = VTCompressionSessionEncodeFrame(
        session_,
        pixel_buffer,
        presentationTime,
        kCMTimeInvalid,
        nullptr,
        nullptr,
        &flags
    );

    if (status != noErr) {
        LOG_ERROR("Failed to encode frame: " << status);
        return false;
    }

    frame_count_++;
    return true;
}

void VideoEncoder::forceKeyframe() {
    if (session_) {
        VTSessionSetProperty(session_,
            kVTCompressionPropertyKey_ForceKeyFrame,
            kCFBooleanTrue);
    }
}

void VideoEncoder::setBitrate(int bitrate) {
    if (session_) {
        CFNumberRef bitrateNum = CFNumberCreate(kCFAllocatorDefault, kCFNumberIntType, &bitrate);
        VTSessionSetProperty(session_,
            kVTCompressionPropertyKey_AverageBitRate,
            bitrateNum);
        CFRelease(bitrateNum);
        settings_.bitrate = bitrate;
        LOG_INFO("Bitrate updated to " << bitrate);
    }
}

void VideoEncoder::shutdown() {
    if (session_) {
        VTCompressionSessionCompleteFrames(session_, kCMTimeInvalid);
        VTCompressionSessionInvalidate(session_);
        CFRelease(session_);
        session_ = nullptr;
        LOG_INFO("Video encoder shutdown");
    }
}

void VideoEncoder::compressionOutputCallback(
    void *outputCallbackRefCon,
    void *sourceFrameRefCon,
    OSStatus status,
    VTEncodeInfoFlags infoFlags,
    CMSampleBufferRef sampleBuffer) {

    if (status != noErr) {
        LOG_ERROR("Compression callback error: " << status);
        return;
    }

    auto *encoder = static_cast<VideoEncoder*>(outputCallbackRefCon);
    encoder->handleEncodedFrame(sampleBuffer);
}

void VideoEncoder::handleEncodedFrame(CMSampleBufferRef sampleBuffer) {
    if (!callback_) {
        return;
    }

    CFArrayRef attachments = CMSampleBufferGetSampleAttachmentsArray(sampleBuffer, false);
    bool is_keyframe = false;

    if (attachments && CFArrayGetCount(attachments) > 0) {
        CFDictionaryRef attachment = (CFDictionaryRef)CFArrayGetValueAtIndex(attachments, 0);
        is_keyframe = !CFDictionaryContainsKey(attachment, kCMSampleAttachmentKey_NotSync);
    }

    CMBlockBufferRef blockBuffer = CMSampleBufferGetDataBuffer(sampleBuffer);
    if (!blockBuffer) {
        return;
    }

    size_t totalLength;
    char *dataPointer;
    OSStatus status = CMBlockBufferGetDataPointer(blockBuffer, 0, nullptr, &totalLength, &dataPointer);

    if (status != noErr) {
        return;
    }

    EncodedFrame frame;
    frame.data.assign(dataPointer, dataPointer + totalLength);
    frame.timestamp = CMTimeGetSeconds(CMSampleBufferGetPresentationTimeStamp(sampleBuffer)) * 1000000;
    frame.is_keyframe = is_keyframe;
    frame.width = settings_.width;
    frame.height = settings_.height;

    callback_(frame);
}

} // namespace codec
} // namespace gupt
