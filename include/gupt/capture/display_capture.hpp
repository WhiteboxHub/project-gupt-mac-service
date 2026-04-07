#pragma once

#include "frame_buffer.hpp"
#include <functional>
#include <CoreGraphics/CoreGraphics.h>

namespace gupt {
namespace capture {

using FrameCallback = std::function<void(const FrameBuffer& frame)>;

class DisplayCapture {
public:
    DisplayCapture(CGDirectDisplayID display_id);
    ~DisplayCapture();

    // Start capturing
    bool start(int fps, FrameCallback callback);

    // Stop capturing
    void stop();

    // Check if running
    bool isRunning() const { return running_; }

    // Get display info
    size_t getWidth() const;
    size_t getHeight() const;
    CGDirectDisplayID getDisplayID() const { return display_id_; }

private:
    CGDirectDisplayID display_id_;
    CGDisplayStreamRef stream_;
    FrameCallback callback_;
    bool running_;

    dispatch_queue_t capture_queue_;
};

} // namespace capture
} // namespace gupt
