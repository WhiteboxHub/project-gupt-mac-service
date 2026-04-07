#import "gupt/input/keyboard_injector.hpp"
#import "gupt/common/logger.hpp"

namespace gupt {
namespace input {

KeyboardInjector::KeyboardInjector()
    : initialized_(false) {
}

KeyboardInjector::~KeyboardInjector() {
}

bool KeyboardInjector::initialize() {
    // Check accessibility permissions
    NSDictionary *options = @{(__bridge id)kAXTrustedCheckOptionPrompt: @YES};
    bool accessibilityEnabled = AXIsProcessTrustedWithOptions((__bridge CFDictionaryRef)options);

    if (!accessibilityEnabled) {
        LOG_WARNING("Accessibility permission not granted");
    }

    initialized_ = true;
    LOG_INFO("Keyboard injector initialized");
    return true;
}

bool KeyboardInjector::injectKeyEvent(const KeyboardEvent& event) {
    if (!initialized_) {
        LOG_ERROR("Keyboard injector not initialized");
        return false;
    }

    CGEventRef cgEvent = CGEventCreateKeyboardEvent(
        nullptr,
        event.keycode,
        event.is_down
    );

    if (!cgEvent) {
        LOG_ERROR("Failed to create keyboard event");
        return false;
    }

    // Set modifiers
    CGEventSetFlags(cgEvent, event.modifiers);

    CGEventPost(kCGHIDEventTap, cgEvent);
    CFRelease(cgEvent);

    return true;
}

bool KeyboardInjector::injectKeyPress(CGKeyCode keycode, CGEventFlags modifiers) {
    KeyboardEvent event;
    event.keycode = keycode;
    event.is_down = true;
    event.modifiers = modifiers;

    return injectKeyEvent(event);
}

bool KeyboardInjector::injectKeyRelease(CGKeyCode keycode) {
    KeyboardEvent event;
    event.keycode = keycode;
    event.is_down = false;
    event.modifiers = 0;

    return injectKeyEvent(event);
}

} // namespace input
} // namespace gupt
