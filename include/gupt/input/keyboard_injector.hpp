#pragma once

#include "input_types.hpp"

namespace gupt {
namespace input {

class KeyboardInjector {
public:
    KeyboardInjector();
    ~KeyboardInjector();

    // Initialize
    bool initialize();

    // Inject key press/release
    bool injectKeyEvent(const KeyboardEvent& event);

    // Inject key press with modifiers
    bool injectKeyPress(CGKeyCode keycode, CGEventFlags modifiers);

    // Inject key release
    bool injectKeyRelease(CGKeyCode keycode);

private:
    bool initialized_;
};

} // namespace input
} // namespace gupt
