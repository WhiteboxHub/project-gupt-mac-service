#pragma once

#include "gupt/common/types.hpp"
#include "gupt/network/connection_manager.hpp"
#include "gupt/codec/video_decoder.hpp"
#include "gupt/input/input_capture_manager.hpp"
#include <memory>
#include <atomic>
#include <functional>

namespace gupt {
namespace receiver {

using FrameReadyCallback = std::function<void(CVPixelBufferRef, uint64_t)>;

class ReceiverController {
public:
    ReceiverController();
    ~ReceiverController();

    // Connect to host
    bool connect(const std::string& host, common::Port port, const std::string& password);

    // Disconnect
    void disconnect();

    // Check if connected
    bool isConnected() const { return connected_; }

    // Set frame callback for rendering
    void setFrameCallback(FrameReadyCallback callback) { frame_callback_ = callback; }

    // Send input events
    bool sendMouseMove(float x, float y);
    bool sendMouseButton(common::MouseButton button, bool is_down);
    bool sendMouseScroll(float delta_x, float delta_y);
    bool sendKeyPress(uint16_t keycode, bool is_down, uint8_t modifiers);

private:
    void onServerMessage(const network::Message& msg);
    void onConnectionStatus(bool connected);
    void onVideoData(const uint8_t* data, size_t size);
    void onFrameDecoded(CVPixelBufferRef pixel_buffer, uint64_t timestamp);

    std::unique_ptr<network::ReceiverConnectionManager> connection_manager_;
    std::unique_ptr<codec::VideoDecoder> decoder_;
    std::unique_ptr<input::InputCaptureManager> input_capture_;

    FrameReadyCallback frame_callback_;
    std::atomic<bool> connected_;
};

} // namespace receiver
} // namespace gupt
