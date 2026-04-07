#pragma once

#include "input_types.hpp"

namespace gupt {
namespace input {

class MouseInjector {
public:
    MouseInjector();
    ~MouseInjector();

    // Initialize
    bool initialize();

    // Inject mouse move
    bool injectMouseMove(float x, float y);

    // Inject mouse button
    bool injectMouseButton(const MouseButtonEvent& event);

    // Inject mouse scroll
    bool injectMouseScroll(const MouseScrollEvent& event);

    // Get current position
    MousePosition getCurrentPosition() const { return current_position_; }

private:
    MousePosition current_position_;
    bool initialized_;
};

} // namespace input
} // namespace gupt
