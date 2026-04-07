#import "gupt/input/mouse_injector.hpp"
#import "gupt/common/logger.hpp"

namespace gupt {
namespace input {

CGEventType mouseButtonToCGEventType(common::MouseButton button, bool is_down) {
    switch (button) {
        case common::MouseButton::LEFT:
            return is_down ? kCGEventLeftMouseDown : kCGEventLeftMouseUp;
        case common::MouseButton::RIGHT:
            return is_down ? kCGEventRightMouseDown : kCGEventRightMouseUp;
        case common::MouseButton::MIDDLE:
            return is_down ? kCGEventOtherMouseDown : kCGEventOtherMouseUp;
        default:
            return kCGEventMouseMoved;
    }
}

CGMouseButton mouseButtonToCGMouseButton(common::MouseButton button) {
    switch (button) {
        case common::MouseButton::LEFT:   return kCGMouseButtonLeft;
        case common::MouseButton::RIGHT:  return kCGMouseButtonRight;
        case common::MouseButton::MIDDLE: return kCGMouseButtonCenter;
        default: return kCGMouseButtonLeft;
    }
}

MouseInjector::MouseInjector()
    : current_position_{0, 0}
    , initialized_(false) {
}

MouseInjector::~MouseInjector() {
}

bool MouseInjector::initialize() {
    // Check accessibility permissions
    NSDictionary *options = @{(__bridge id)kAXTrustedCheckOptionPrompt: @YES};
    bool accessibilityEnabled = AXIsProcessTrustedWithOptions((__bridge CFDictionaryRef)options);

    if (!accessibilityEnabled) {
        LOG_WARNING("Accessibility permission not granted");
        // Continue anyway - user will need to grant it
    }

    initialized_ = true;
    LOG_INFO("Mouse injector initialized");
    return true;
}

bool MouseInjector::injectMouseMove(float x, float y) {
    if (!initialized_) {
        LOG_ERROR("Mouse injector not initialized");
        return false;
    }

    CGPoint point = CGPointMake(x, y);

    CGEventRef event = CGEventCreateMouseEvent(
        nullptr,
        kCGEventMouseMoved,
        point,
        kCGMouseButtonLeft
    );

    if (!event) {
        LOG_ERROR("Failed to create mouse move event");
        return false;
    }

    CGEventPost(kCGHIDEventTap, event);
    CFRelease(event);

    current_position_.x = x;
    current_position_.y = y;

    return true;
}

bool MouseInjector::injectMouseButton(const MouseButtonEvent& event) {
    if (!initialized_) {
        LOG_ERROR("Mouse injector not initialized");
        return false;
    }

    CGPoint point = CGPointMake(event.position.x, event.position.y);
    CGEventType eventType = mouseButtonToCGEventType(event.button, event.is_down);
    CGMouseButton cgButton = mouseButtonToCGMouseButton(event.button);

    CGEventRef cgEvent = CGEventCreateMouseEvent(
        nullptr,
        eventType,
        point,
        cgButton
    );

    if (!cgEvent) {
        LOG_ERROR("Failed to create mouse button event");
        return false;
    }

    CGEventPost(kCGHIDEventTap, cgEvent);
    CFRelease(cgEvent);

    current_position_ = event.position;
    return true;
}

bool MouseInjector::injectMouseScroll(const MouseScrollEvent& event) {
    if (!initialized_) {
        LOG_ERROR("Mouse injector not initialized");
        return false;
    }

    CGEventRef cgEvent = CGEventCreateScrollWheelEvent(
        nullptr,
        kCGScrollEventUnitPixel,
        2,  // Number of wheels (vertical + horizontal)
        static_cast<int32_t>(event.delta_y),
        static_cast<int32_t>(event.delta_x)
    );

    if (!cgEvent) {
        LOG_ERROR("Failed to create scroll event");
        return false;
    }

    CGEventPost(kCGHIDEventTap, cgEvent);
    CFRelease(cgEvent);

    return true;
}

} // namespace input
} // namespace gupt
