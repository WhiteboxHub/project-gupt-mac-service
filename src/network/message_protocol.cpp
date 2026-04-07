#include "gupt/network/message_protocol.hpp"
#include "gupt/common/logger.hpp"
#include <cstring>
#include <arpa/inet.h>

namespace gupt {
namespace network {

// Helper functions for endianness
void MessageProtocol::writeUint16(uint8_t* dest, uint16_t value) {
    uint16_t net_value = htons(value);
    std::memcpy(dest, &net_value, sizeof(uint16_t));
}

void MessageProtocol::writeUint32(uint8_t* dest, uint32_t value) {
    uint32_t net_value = htonl(value);
    std::memcpy(dest, &net_value, sizeof(uint32_t));
}

void MessageProtocol::writeUint64(uint8_t* dest, uint64_t value) {
    uint32_t high = htonl(static_cast<uint32_t>(value >> 32));
    uint32_t low = htonl(static_cast<uint32_t>(value & 0xFFFFFFFF));
    std::memcpy(dest, &high, sizeof(uint32_t));
    std::memcpy(dest + 4, &low, sizeof(uint32_t));
}

void MessageProtocol::writeFloat(uint8_t* dest, float value) {
    std::memcpy(dest, &value, sizeof(float));
}

uint16_t MessageProtocol::readUint16(const uint8_t* src) {
    uint16_t value;
    std::memcpy(&value, src, sizeof(uint16_t));
    return ntohs(value);
}

uint32_t MessageProtocol::readUint32(const uint8_t* src) {
    uint32_t value;
    std::memcpy(&value, src, sizeof(uint32_t));
    return ntohl(value);
}

uint64_t MessageProtocol::readUint64(const uint8_t* src) {
    uint32_t high = readUint32(src);
    uint32_t low = readUint32(src + 4);
    return (static_cast<uint64_t>(high) << 32) | low;
}

float MessageProtocol::readFloat(const uint8_t* src) {
    float value;
    std::memcpy(&value, src, sizeof(float));
    return value;
}

// Message serialization
std::vector<uint8_t> MessageProtocol::serialize(const Message& msg) {
    std::vector<uint8_t> buffer;
    buffer.resize(MessageHeader::SIZE + msg.payload.size());

    // Write header
    writeUint32(&buffer[0], PROTOCOL_MAGIC);
    writeUint16(&buffer[4], static_cast<uint16_t>(msg.type));
    writeUint32(&buffer[6], static_cast<uint32_t>(msg.payload.size()));

    // Write payload
    if (!msg.payload.empty()) {
        std::memcpy(&buffer[MessageHeader::SIZE], msg.payload.data(), msg.payload.size());
    }

    return buffer;
}

bool MessageProtocol::deserialize(const uint8_t* data, size_t size, Message& msg) {
    if (size < MessageHeader::SIZE) {
        LOG_ERROR("Message too small: " << size);
        return false;
    }

    // Read header
    uint32_t magic = readUint32(&data[0]);
    if (!validateMagic(magic)) {
        LOG_ERROR("Invalid magic number: 0x" << std::hex << magic);
        return false;
    }

    uint16_t type = readUint16(&data[4]);
    uint32_t length = readUint32(&data[6]);

    if (size < MessageHeader::SIZE + length) {
        LOG_ERROR("Message size mismatch. Expected: " << (MessageHeader::SIZE + length)
                  << ", Got: " << size);
        return false;
    }

    // Build message
    msg.type = static_cast<common::MessageType>(type);
    msg.payload.resize(length);
    if (length > 0) {
        std::memcpy(msg.payload.data(), &data[MessageHeader::SIZE], length);
    }

    return true;
}

// Payload serialization implementations
std::vector<uint8_t> AuthRequest::serialize() const {
    std::vector<uint8_t> data(sizeof(AuthRequest));
    size_t offset = 0;

    std::memcpy(&data[offset], &version, sizeof(version));
    offset += sizeof(version);
    std::memcpy(&data[offset], password_hash, sizeof(password_hash));
    offset += sizeof(password_hash);
    std::memcpy(&data[offset], client_id, sizeof(client_id));

    return data;
}

AuthRequest AuthRequest::deserialize(const uint8_t* data, size_t size) {
    AuthRequest req{};
    if (size < sizeof(AuthRequest)) {
        return req;
    }

    size_t offset = 0;
    std::memcpy(&req.version, &data[offset], sizeof(req.version));
    offset += sizeof(req.version);
    std::memcpy(req.password_hash, &data[offset], sizeof(req.password_hash));
    offset += sizeof(req.password_hash);
    std::memcpy(req.client_id, &data[offset], sizeof(req.client_id));

    return req;
}

std::vector<uint8_t> AuthResponse::serialize() const {
    std::vector<uint8_t> data(sizeof(AuthResponse));
    size_t offset = 0;

    data[offset++] = success ? 1 : 0;
    std::memcpy(&data[offset], session_token, sizeof(session_token));
    offset += sizeof(session_token);
    std::memcpy(&data[offset], message, sizeof(message));

    return data;
}

AuthResponse AuthResponse::deserialize(const uint8_t* data, size_t size) {
    AuthResponse resp{};
    if (size < sizeof(AuthResponse)) {
        return resp;
    }

    size_t offset = 0;
    resp.success = (data[offset++] != 0);
    std::memcpy(resp.session_token, &data[offset], sizeof(resp.session_token));
    offset += sizeof(resp.session_token);
    std::memcpy(resp.message, &data[offset], sizeof(resp.message));

    return resp;
}

std::vector<uint8_t> VideoFrame::serialize() const {
    std::vector<uint8_t> buffer(21 + data.size());
    size_t offset = 0;

    MessageProtocol::writeUint64(&buffer[offset], timestamp);
    offset += 8;
    MessageProtocol::writeUint32(&buffer[offset], frame_number);
    offset += 4;
    MessageProtocol::writeUint16(&buffer[offset], width);
    offset += 2;
    MessageProtocol::writeUint16(&buffer[offset], height);
    offset += 2;
    buffer[offset++] = is_keyframe ? 1 : 0;
    MessageProtocol::writeUint32(&buffer[offset], static_cast<uint32_t>(data.size()));
    offset += 4;

    if (!data.empty()) {
        std::memcpy(&buffer[offset], data.data(), data.size());
    }

    return buffer;
}

VideoFrame VideoFrame::deserialize(const uint8_t* data_ptr, size_t size) {
    VideoFrame frame{};
    if (size < 21) {
        return frame;
    }

    size_t offset = 0;
    frame.timestamp = MessageProtocol::readUint64(&data_ptr[offset]);
    offset += 8;
    frame.frame_number = MessageProtocol::readUint32(&data_ptr[offset]);
    offset += 4;
    frame.width = MessageProtocol::readUint16(&data_ptr[offset]);
    offset += 2;
    frame.height = MessageProtocol::readUint16(&data_ptr[offset]);
    offset += 2;
    frame.is_keyframe = (data_ptr[offset++] != 0);
    uint32_t data_size = MessageProtocol::readUint32(&data_ptr[offset]);
    offset += 4;

    if (size >= offset + data_size) {
        frame.data.resize(data_size);
        std::memcpy(frame.data.data(), &data_ptr[offset], data_size);
    }

    return frame;
}

std::vector<uint8_t> MouseMove::serialize() const {
    std::vector<uint8_t> data(8);
    MessageProtocol::writeFloat(&data[0], x);
    MessageProtocol::writeFloat(&data[4], y);
    return data;
}

MouseMove MouseMove::deserialize(const uint8_t* data, size_t size) {
    MouseMove move{};
    if (size >= 8) {
        move.x = MessageProtocol::readFloat(&data[0]);
        move.y = MessageProtocol::readFloat(&data[4]);
    }
    return move;
}

std::vector<uint8_t> MouseButton::serialize() const {
    std::vector<uint8_t> data(2);
    data[0] = static_cast<uint8_t>(button);
    data[1] = is_down ? 1 : 0;
    return data;
}

MouseButton MouseButton::deserialize(const uint8_t* data, size_t size) {
    MouseButton btn{};
    if (size >= 2) {
        btn.button = static_cast<common::MouseButton>(data[0]);
        btn.is_down = (data[1] != 0);
    }
    return btn;
}

std::vector<uint8_t> MouseScroll::serialize() const {
    std::vector<uint8_t> data(8);
    MessageProtocol::writeFloat(&data[0], delta_x);
    MessageProtocol::writeFloat(&data[4], delta_y);
    return data;
}

MouseScroll MouseScroll::deserialize(const uint8_t* data, size_t size) {
    MouseScroll scroll{};
    if (size >= 8) {
        scroll.delta_x = MessageProtocol::readFloat(&data[0]);
        scroll.delta_y = MessageProtocol::readFloat(&data[4]);
    }
    return scroll;
}

std::vector<uint8_t> KeyboardEvent::serialize() const {
    std::vector<uint8_t> data(4);
    MessageProtocol::writeUint16(&data[0], keycode);
    data[2] = is_down ? 1 : 0;
    data[3] = modifiers;
    return data;
}

KeyboardEvent KeyboardEvent::deserialize(const uint8_t* data, size_t size) {
    KeyboardEvent event{};
    if (size >= 4) {
        event.keycode = MessageProtocol::readUint16(&data[0]);
        event.is_down = (data[2] != 0);
        event.modifiers = data[3];
    }
    return event;
}

std::vector<uint8_t> VideoConfig::serialize() const {
    std::vector<uint8_t> data(9);
    size_t offset = 0;
    MessageProtocol::writeUint16(&data[offset], width);
    offset += 2;
    MessageProtocol::writeUint16(&data[offset], height);
    offset += 2;
    data[offset++] = fps;
    MessageProtocol::writeUint32(&data[offset], bitrate);
    return data;
}

VideoConfig VideoConfig::deserialize(const uint8_t* data, size_t size) {
    VideoConfig config{};
    if (size >= 9) {
        size_t offset = 0;
        config.width = MessageProtocol::readUint16(&data[offset]);
        offset += 2;
        config.height = MessageProtocol::readUint16(&data[offset]);
        offset += 2;
        config.fps = data[offset++];
        config.bitrate = MessageProtocol::readUint32(&data[offset]);
    }
    return config;
}

} // namespace network
} // namespace gupt
