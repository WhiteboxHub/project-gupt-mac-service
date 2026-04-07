#pragma once

#include "gupt/common/types.hpp"
#include <vector>
#include <cstring>

namespace gupt {
namespace network {

constexpr uint32_t PROTOCOL_MAGIC = 0x52445350; // 'RDSP'
constexpr uint32_t PROTOCOL_VERSION = 1;

// Message header structure (10 bytes)
struct MessageHeader {
    uint32_t magic;      // Magic number for validation
    uint16_t type;       // Message type
    uint32_t length;     // Payload length

    static constexpr size_t SIZE = 10;
};

// Complete message
struct Message {
    common::MessageType type;
    std::vector<uint8_t> payload;

    Message() : type(common::MessageType::ERROR) {}
    Message(common::MessageType t, std::vector<uint8_t> p)
        : type(t), payload(std::move(p)) {}
};

// Protocol payloads
struct AuthRequest {
    uint32_t version;
    uint8_t password_hash[32];  // SHA-256
    char client_id[64];

    std::vector<uint8_t> serialize() const;
    static AuthRequest deserialize(const uint8_t* data, size_t size);
};

struct AuthResponse {
    bool success;
    uint8_t session_token[32];
    char message[128];

    std::vector<uint8_t> serialize() const;
    static AuthResponse deserialize(const uint8_t* data, size_t size);
};

struct VideoConfig {
    uint16_t width;
    uint16_t height;
    uint8_t fps;
    uint32_t bitrate;

    std::vector<uint8_t> serialize() const;
    static VideoConfig deserialize(const uint8_t* data, size_t size);
};

struct VideoFrame {
    uint64_t timestamp;
    uint32_t frame_number;
    uint16_t width;
    uint16_t height;
    bool is_keyframe;
    std::vector<uint8_t> data;

    std::vector<uint8_t> serialize() const;
    static VideoFrame deserialize(const uint8_t* data, size_t size);
};

struct MouseMove {
    float x;
    float y;

    std::vector<uint8_t> serialize() const;
    static MouseMove deserialize(const uint8_t* data, size_t size);
};

struct MouseButton {
    common::MouseButton button;
    bool is_down;

    std::vector<uint8_t> serialize() const;
    static MouseButton deserialize(const uint8_t* data, size_t size);
};

struct MouseScroll {
    float delta_x;
    float delta_y;

    std::vector<uint8_t> serialize() const;
    static MouseScroll deserialize(const uint8_t* data, size_t size);
};

struct KeyboardEvent {
    uint16_t keycode;
    bool is_down;
    uint8_t modifiers;

    std::vector<uint8_t> serialize() const;
    static KeyboardEvent deserialize(const uint8_t* data, size_t size);
};

// Protocol serialization/deserialization
class MessageProtocol {
public:
    // Serialize message to bytes
    static std::vector<uint8_t> serialize(const Message& msg);

    // Deserialize bytes to message
    static bool deserialize(const uint8_t* data, size_t size, Message& msg);

    // Get header size
    static constexpr size_t getHeaderSize() { return MessageHeader::SIZE; }

    // Validate magic number
    static bool validateMagic(uint32_t magic) { return magic == PROTOCOL_MAGIC; }

private:
    static void writeUint16(uint8_t* dest, uint16_t value);
    static void writeUint32(uint8_t* dest, uint32_t value);
    static void writeUint64(uint8_t* dest, uint64_t value);
    static void writeFloat(uint8_t* dest, float value);

    static uint16_t readUint16(const uint8_t* src);
    static uint32_t readUint32(const uint8_t* src);
    static uint64_t readUint64(const uint8_t* src);
    static float readFloat(const uint8_t* src);
};

} // namespace network
} // namespace gupt
