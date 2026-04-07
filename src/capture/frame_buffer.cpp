#include "gupt/capture/frame_buffer.hpp"
#include "gupt/common/logger.hpp"

namespace gupt {
namespace capture {

FrameBuffer::FrameBuffer()
    : pixel_buffer_(nullptr)
    , timestamp_(0)
    , locked_(false) {
}

FrameBuffer::~FrameBuffer() {
    if (locked_) {
        unlockBaseAddress();
    }
    if (pixel_buffer_) {
        CVPixelBufferRelease(pixel_buffer_);
    }
}

void FrameBuffer::setPixelBuffer(CVPixelBufferRef pixel_buffer) {
    if (locked_) {
        unlockBaseAddress();
    }

    if (pixel_buffer_) {
        CVPixelBufferRelease(pixel_buffer_);
    }

    pixel_buffer_ = pixel_buffer;
    if (pixel_buffer_) {
        CVPixelBufferRetain(pixel_buffer_);
    }
}

const uint8_t* FrameBuffer::lockBaseAddress() {
    if (!pixel_buffer_) {
        return nullptr;
    }

    if (locked_) {
        return reinterpret_cast<const uint8_t*>(CVPixelBufferGetBaseAddress(pixel_buffer_));
    }

    CVPixelBufferLockBaseAddress(pixel_buffer_, kCVPixelBufferLock_ReadOnly);
    locked_ = true;

    return reinterpret_cast<const uint8_t*>(CVPixelBufferGetBaseAddress(pixel_buffer_));
}

void FrameBuffer::unlockBaseAddress() {
    if (pixel_buffer_ && locked_) {
        CVPixelBufferUnlockBaseAddress(pixel_buffer_, kCVPixelBufferLock_ReadOnly);
        locked_ = false;
    }
}

size_t FrameBuffer::getWidth() const {
    return pixel_buffer_ ? CVPixelBufferGetWidth(pixel_buffer_) : 0;
}

size_t FrameBuffer::getHeight() const {
    return pixel_buffer_ ? CVPixelBufferGetHeight(pixel_buffer_) : 0;
}

size_t FrameBuffer::getBytesPerRow() const {
    return pixel_buffer_ ? CVPixelBufferGetBytesPerRow(pixel_buffer_) : 0;
}

} // namespace capture
} // namespace gupt
