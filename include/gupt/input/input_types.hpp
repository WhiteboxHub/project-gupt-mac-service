#pragma once

#include "gupt/common/types.hpp"
#include <CoreGraphics/CoreGraphics.h>

namespace gupt {
namespace input {

struct MousePosition {
    float x;
    float y;
};

struct MouseButtonEvent {
    common::MouseButton button;
    bool is_down;
    MousePosition position;
};

struct MouseScrollEvent {
    float delta_x;
    float delta_y;
    MousePosition position;
};

struct KeyboardEvent {
    CGKeyCode keycode;
    bool is_down;
    CGEventFlags modifiers;
};

// Convert common types to CG types
CGEventType mouseButtonToCGEventType(common::MouseButton button, bool is_down);
CGMouseButton mouseButtonToCGMouseButton(common::MouseButton button);

} // namespace input
} // namespace gupt
