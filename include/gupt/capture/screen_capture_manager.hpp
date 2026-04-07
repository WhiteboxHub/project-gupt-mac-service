#pragma once

#include "display_capture.hpp"
#include "frame_buffer.hpp"
#include <memory>
#include <vector>

namespace gupt {
namespace capture {

class ScreenCaptureManager {
public:
    ScreenCaptureManager();
    ~ScreenCaptureManager();

    // Initialize with display ID (0 = main display)
    bool initialize(uint32_t display_id = 0, int fps = 30);

    // Start capturing
    bool startCapture(FrameCallback callback);

    // Stop capturing
    void stopCapture();

    // Check if capturing
    bool isCapturing() const;

    // Get display list
    static std::vector<CGDirectDisplayID> getDisplayList();

    // Get main display
    static CGDirectDisplayID getMainDisplay();

    // Get display dimensions
    static void getDisplaySize(CGDirectDisplayID display_id,
                               size_t& width, size_t& height);

private:
    std::unique_ptr<DisplayCapture> display_capture_;
    FrameCallback frame_callback_;
    bool capturing_;
};

} // namespace capture
} // namespace gupt
