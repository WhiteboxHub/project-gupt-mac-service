#pragma once

#include <cstdint>
#include <string>
#include <vector>
#include <memory>
#include <functional>
#include <chrono>

namespace gupt {
namespace common {

// Time types
using TimePoint = std::chrono::steady_clock::time_point;
using Duration = std::chrono::milliseconds;

// Network types
using Port = uint16_t;
using IPAddress = std::string;

// Message types (protocol)
enum class MessageType : uint16_t {
    // Control messages
    AUTH_REQUEST = 0x0001,
    AUTH_RESPONSE = 0x0002,
    START_STREAM = 0x0010,
    STOP_STREAM = 0x0011,
    KEEPALIVE = 0x0020,
    DISCONNECT = 0x0021,

    // Video messages
    VIDEO_FRAME = 0x0100,
    VIDEO_CONFIG = 0x0101,
    REQUEST_KEYFRAME = 0x0102,

    // Input messages
    MOUSE_MOVE = 0x0200,
    MOUSE_BUTTON = 0x0201,
    MOUSE_SCROLL = 0x0202,
    KEYBOARD_EVENT = 0x0210,

    // Status messages
    ERROR = 0xFFFF
};

// Mouse button types
enum class MouseButton : uint8_t {
    LEFT = 0,
    RIGHT = 1,
    MIDDLE = 2
};

// Keyboard modifier keys
enum class KeyModifier : uint8_t {
    NONE = 0x00,
    SHIFT = 0x01,
    CONTROL = 0x02,
    ALT = 0x04,
    COMMAND = 0x08
};

// Error codes
enum class ErrorCode {
    SUCCESS = 0,
    NETWORK_ERROR,
    AUTHENTICATION_FAILED,
    PERMISSION_DENIED,
    ENCODING_ERROR,
    DECODING_ERROR,
    CAPTURE_ERROR,
    INJECTION_ERROR,
    UNKNOWN_ERROR
};

// Result type
template<typename T>
struct Result {
    ErrorCode code;
    std::string message;
    T value;

    bool isSuccess() const { return code == ErrorCode::SUCCESS; }
    bool isError() const { return code != ErrorCode::SUCCESS; }

    static Result<T> success(T val) {
        return Result<T>{ErrorCode::SUCCESS, "", std::move(val)};
    }

    static Result<T> error(ErrorCode ec, const std::string& msg) {
        return Result<T>{ec, msg, T{}};
    }
};

// Specialized for void
template<>
struct Result<void> {
    ErrorCode code;
    std::string message;

    bool isSuccess() const { return code == ErrorCode::SUCCESS; }
    bool isError() const { return code != ErrorCode::SUCCESS; }

    static Result<void> success() {
        return Result<void>{ErrorCode::SUCCESS, ""};
    }

    static Result<void> error(ErrorCode ec, const std::string& msg) {
        return Result<void>{ec, msg};
    }
};

// Callback types
using ConnectionCallback = std::function<void(bool connected)>;
using ErrorCallback = std::function<void(ErrorCode, const std::string&)>;
using DataCallback = std::function<void(const uint8_t* data, size_t size)>;

} // namespace common
} // namespace gupt
