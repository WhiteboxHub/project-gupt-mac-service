#pragma once

#include "input_types.hpp"
#include <functional>

namespace gupt {
namespace input {

using MouseEventCallback = std::function<void(const MouseButtonEvent&)>;
using MouseMoveCallback = std::function<void(const MousePosition&)>;
using MouseScrollCallback = std::function<void(const MouseScrollEvent&)>;
using KeyEventCallback = std::function<void(const KeyboardEvent&)>;

class InputCaptureManager {
public:
    InputCaptureManager();
    ~InputCaptureManager();

    // Initialize
    bool initialize();

    // Start capturing input
    bool startCapture();

    // Stop capturing
    void stopCapture();

    // Set callbacks
    void setMouseEventCallback(MouseEventCallback callback) { mouse_event_callback_ = callback; }
    void setMouseMoveCallback(MouseMoveCallback callback) { mouse_move_callback_ = callback; }
    void setMouseScrollCallback(MouseScrollCallback callback) { mouse_scroll_callback_ = callback; }
    void setKeyEventCallback(KeyEventCallback callback) { key_event_callback_ = callback; }

    // Check if capturing
    bool isCapturing() const { return capturing_; }

private:
    MouseEventCallback mouse_event_callback_;
    MouseMoveCallback mouse_move_callback_;
    MouseScrollCallback mouse_scroll_callback_;
    KeyEventCallback key_event_callback_;

    bool initialized_;
    bool capturing_;
};

} // namespace input
} // namespace gupt
