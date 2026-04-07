#pragma once

#include <CoreVideo/CoreVideo.h>
#include <cstdint>
#include <memory>

namespace gupt {
namespace capture {

class FrameBuffer {
public:
    FrameBuffer();
    ~FrameBuffer();

    // Set pixel buffer (retains it)
    void setPixelBuffer(CVPixelBufferRef pixel_buffer);

    // Get pixel buffer
    CVPixelBufferRef getPixelBuffer() const { return pixel_buffer_; }

    // Get raw data (locks pixel buffer)
    const uint8_t* lockBaseAddress();
    void unlockBaseAddress();

    // Get dimensions
    size_t getWidth() const;
    size_t getHeight() const;
    size_t getBytesPerRow() const;

    // Get timestamp
    uint64_t getTimestamp() const { return timestamp_; }
    void setTimestamp(uint64_t timestamp) { timestamp_ = timestamp; }

    // Check if valid
    bool isValid() const { return pixel_buffer_ != nullptr; }

private:
    CVPixelBufferRef pixel_buffer_;
    uint64_t timestamp_;
    bool locked_;
};

} // namespace capture
} // namespace gupt
