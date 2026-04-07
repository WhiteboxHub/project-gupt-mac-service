#import "gupt/input/input_injector.hpp"
#import "gupt/common/logger.hpp"

namespace gupt {
namespace input {

InputInjector::InputInjector()
    : initialized_(false) {

    mouse_injector_ = std::make_unique<MouseInjector>();
    keyboard_injector_ = std::make_unique<KeyboardInjector>();
}

InputInjector::~InputInjector() {
}

bool InputInjector::initialize() {
    if (initialized_) {
        return true;
    }

    if (!mouse_injector_->initialize()) {
        LOG_ERROR("Failed to initialize mouse injector");
        return false;
    }

    if (!keyboard_injector_->initialize()) {
        LOG_ERROR("Failed to initialize keyboard injector");
        return false;
    }

    initialized_ = true;
    LOG_INFO("Input injector initialized");
    return true;
}

bool InputInjector::injectMouseMove(float x, float y) {
    if (!initialized_) {
        LOG_ERROR("Input injector not initialized");
        return false;
    }

    return mouse_injector_->injectMouseMove(x, y);
}

bool InputInjector::injectMouseButton(common::MouseButton button, bool is_down) {
    if (!initialized_) {
        LOG_ERROR("Input injector not initialized");
        return false;
    }

    MouseButtonEvent event;
    event.button = button;
    event.is_down = is_down;
    event.position = mouse_injector_->getCurrentPosition();

    return mouse_injector_->injectMouseButton(event);
}

bool InputInjector::injectMouseScroll(float delta_x, float delta_y) {
    if (!initialized_) {
        LOG_ERROR("Input injector not initialized");
        return false;
    }

    MouseScrollEvent event;
    event.delta_x = delta_x;
    event.delta_y = delta_y;
    event.position = mouse_injector_->getCurrentPosition();

    return mouse_injector_->injectMouseScroll(event);
}

bool InputInjector::injectKeyPress(CGKeyCode keycode, bool is_down, CGEventFlags modifiers) {
    if (!initialized_) {
        LOG_ERROR("Input injector not initialized");
        return false;
    }

    KeyboardEvent event;
    event.keycode = keycode;
    event.is_down = is_down;
    event.modifiers = modifiers;

    return keyboard_injector_->injectKeyEvent(event);
}

} // namespace input
} // namespace gupt
