#import "gupt/capture/screen_capture_manager.hpp"
#import "gupt/common/logger.hpp"

namespace gupt {
namespace capture {

ScreenCaptureManager::ScreenCaptureManager()
    : capturing_(false) {
}

ScreenCaptureManager::~ScreenCaptureManager() {
    stopCapture();
}

bool ScreenCaptureManager::initialize(uint32_t display_id, int fps) {
    CGDirectDisplayID cg_display_id;

    if (display_id == 0) {
        cg_display_id = getMainDisplay();
    } else {
        cg_display_id = static_cast<CGDirectDisplayID>(display_id);
    }

    LOG_INFO("Initializing screen capture for display " << cg_display_id);

    display_capture_ = std::make_unique<DisplayCapture>(cg_display_id);

    return true;
}

bool ScreenCaptureManager::startCapture(FrameCallback callback) {
    if (capturing_) {
        LOG_WARNING("Already capturing");
        return false;
    }

    if (!display_capture_) {
        LOG_ERROR("Display capture not initialized");
        return false;
    }

    frame_callback_ = callback;

    int fps = 30; // Get from config

    if (!display_capture_->start(fps, [this](const FrameBuffer& frame) {
        if (frame_callback_) {
            frame_callback_(frame);
        }
    })) {
        LOG_ERROR("Failed to start display capture");
        return false;
    }

    capturing_ = true;
    LOG_INFO("Screen capture started");
    return true;
}

void ScreenCaptureManager::stopCapture() {
    if (!capturing_) {
        return;
    }

    LOG_INFO("Stopping screen capture");

    if (display_capture_) {
        display_capture_->stop();
    }

    capturing_ = false;
}

bool ScreenCaptureManager::isCapturing() const {
    return capturing_;
}

std::vector<CGDirectDisplayID> ScreenCaptureManager::getDisplayList() {
    uint32_t max_displays = 16;
    CGDirectDisplayID displays[max_displays];
    uint32_t display_count = 0;

    CGError error = CGGetActiveDisplayList(max_displays, displays, &display_count);
    if (error != kCGErrorSuccess) {
        LOG_ERROR("Failed to get display list");
        return {};
    }

    std::vector<CGDirectDisplayID> result;
    for (uint32_t i = 0; i < display_count; ++i) {
        result.push_back(displays[i]);
    }

    return result;
}

CGDirectDisplayID ScreenCaptureManager::getMainDisplay() {
    return CGMainDisplayID();
}

void ScreenCaptureManager::getDisplaySize(CGDirectDisplayID display_id,
                                           size_t& width, size_t& height) {
    width = CGDisplayPixelsWide(display_id);
    height = CGDisplayPixelsHigh(display_id);
}

} // namespace capture
} // namespace gupt
