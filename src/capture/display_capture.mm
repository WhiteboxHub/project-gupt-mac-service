#import "gupt/capture/display_capture.hpp"
#import "gupt/common/logger.hpp"
#import <CoreGraphics/CoreGraphics.h>
#import <IOSurface/IOSurface.h>

namespace gupt {
namespace capture {

DisplayCapture::DisplayCapture(CGDirectDisplayID display_id)
    : display_id_(display_id)
    , stream_(nullptr)
    , running_(false)
    , capture_queue_(nullptr) {

    capture_queue_ = dispatch_queue_create("com.gupt.capture", DISPATCH_QUEUE_SERIAL);
}

DisplayCapture::~DisplayCapture() {
    stop();

    if (capture_queue_) {
        dispatch_release(capture_queue_);
    }
}

bool DisplayCapture::start(int fps, FrameCallback callback) {
    if (running_) {
        LOG_WARNING("Display capture already running");
        return false;
    }

    callback_ = callback;

    size_t width = CGDisplayPixelsWide(display_id_);
    size_t height = CGDisplayPixelsHigh(display_id_);

    LOG_INFO("Starting display capture: " << width << "x" << height << " @ " << fps << " fps");

    // Create display stream
    NSDictionary *properties = @{
        (__bridge NSString *)kCGDisplayStreamShowCursor: @YES,
        (__bridge NSString *)kCGDisplayStreamMinimumFrameTime: @(1.0 / fps)
    };

    stream_ = CGDisplayStreamCreateWithDispatchQueue(
        display_id_,
        width,
        height,
        kCVPixelFormatType_32BGRA,
        (__bridge CFDictionaryRef)properties,
        capture_queue_,
        ^(CGDisplayStreamFrameStatus status,
          uint64_t displayTime,
          IOSurfaceRef frameSurface,
          CGDisplayStreamUpdateRef updateRef) {

            if (status == kCGDisplayStreamFrameStatusFrameComplete && frameSurface) {
                // Convert IOSurface to CVPixelBuffer
                CVPixelBufferRef pixelBuffer = nullptr;
                CVPixelBufferCreateWithIOSurface(
                    kCFAllocatorDefault,
                    frameSurface,
                    nullptr,
                    &pixelBuffer
                );

                if (pixelBuffer) {
                    FrameBuffer frame;
                    frame.setPixelBuffer(pixelBuffer);
                    frame.setTimestamp(displayTime);

                    if (callback_) {
                        callback_(frame);
                    }

                    CVPixelBufferRelease(pixelBuffer);
                }
            }
        }
    );

    if (!stream_) {
        LOG_ERROR("Failed to create display stream");
        return false;
    }

    // Start the stream
    CGError error = CGDisplayStreamStart(stream_);
    if (error != kCGErrorSuccess) {
        LOG_ERROR("Failed to start display stream: " << error);
        CFRelease(stream_);
        stream_ = nullptr;
        return false;
    }

    running_ = true;
    LOG_INFO("Display capture started successfully");
    return true;
}

void DisplayCapture::stop() {
    if (!running_) {
        return;
    }

    LOG_INFO("Stopping display capture");

    if (stream_) {
        CGDisplayStreamStop(stream_);
        CFRelease(stream_);
        stream_ = nullptr;
    }

    running_ = false;
}

size_t DisplayCapture::getWidth() const {
    return CGDisplayPixelsWide(display_id_);
}

size_t DisplayCapture::getHeight() const {
    return CGDisplayPixelsHigh(display_id_);
}

} // namespace capture
} // namespace gupt
