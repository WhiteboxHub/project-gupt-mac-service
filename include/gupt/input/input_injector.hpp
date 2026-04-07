#pragma once

#include "mouse_injector.hpp"
#include "keyboard_injector.hpp"
#include <memory>

namespace gupt {
namespace input {

class InputInjector {
public:
    InputInjector();
    ~InputInjector();

    // Initialize
    bool initialize();

    // Mouse operations
    bool injectMouseMove(float x, float y);
    bool injectMouseButton(common::MouseButton button, bool is_down);
    bool injectMouseScroll(float delta_x, float delta_y);

    // Keyboard operations
    bool injectKeyPress(CGKeyCode keycode, bool is_down, CGEventFlags modifiers = 0);

    // Check if initialized
    bool isInitialized() const { return initialized_; }

private:
    std::unique_ptr<MouseInjector> mouse_injector_;
    std::unique_ptr<KeyboardInjector> keyboard_injector_;
    bool initialized_;
};

} // namespace input
} // namespace gupt
