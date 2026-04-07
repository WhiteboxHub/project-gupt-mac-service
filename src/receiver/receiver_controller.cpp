#include "receiver_controller.hpp"
#include "gupt/common/logger.hpp"
#include "gupt/network/message_protocol.hpp"

namespace gupt {
namespace receiver {

ReceiverController::ReceiverController()
    : connection_manager_(std::make_unique<network::ReceiverConnectionManager>())
    , decoder_(std::make_unique<codec::VideoDecoder>())
    , input_capture_(std::make_unique<input::InputCaptureManager>())
    , connected_(false) {
}

ReceiverController::~ReceiverController() {
    disconnect();
}

bool ReceiverController::connect(const std::string& host, common::Port port,
                                 const std::string& password) {
    if (connected_) {
        LOG_WARNING("Already connected");
        return false;
    }

    LOG_INFO("Connecting to " << host << ":" << port);

    // Set callbacks
    connection_manager_->setMessageCallback([this](const network::Message& msg) {
        onServerMessage(msg);
    });

    connection_manager_->setConnectionCallback([this](bool connected) {
        onConnectionStatus(connected);
    });

    // Connect to host
    if (!connection_manager_->connect(host, port)) {
        LOG_ERROR("Failed to connect to host");
        return false;
    }

    // Send authentication request
    network::AuthRequest auth_req;
    auth_req.version = 1;
    // TODO: Hash password properly
    strncpy(auth_req.client_id, "receiver", sizeof(auth_req.client_id) - 1);

    auto payload = auth_req.serialize();
    network::Message auth_msg(common::MessageType::AUTH_REQUEST, payload);

    if (!connection_manager_->sendMessage(auth_msg)) {
        LOG_ERROR("Failed to send auth request");
        return false;
    }

    // Initialize decoder
    decoder_->initialize(1920, 1080); // TODO: Get from config

    // Set decoder callback
    decoder_->setCallback([this](CVPixelBufferRef buffer, uint64_t timestamp) {
        onFrameDecoded(buffer, timestamp);
    });

    // Start video receiver
    connection_manager_->startVideoReceiver([this](const uint8_t* data, size_t size) {
        onVideoData(data, size);
    });

    connected_ = true;
    LOG_INFO("Connected successfully");
    return true;
}

void ReceiverController::disconnect() {
    if (!connected_) {
        return;
    }

    LOG_INFO("Disconnecting");

    connection_manager_->stopVideoReceiver();
    connection_manager_->stop();
    decoder_->shutdown();

    connected_ = false;
}

bool ReceiverController::sendMouseMove(float x, float y) {
    if (!connected_) {
        return false;
    }

    network::MouseMove move;
    move.x = x;
    move.y = y;

    auto payload = move.serialize();
    network::Message msg(common::MessageType::MOUSE_MOVE, payload);

    return connection_manager_->sendMessage(msg);
}

bool ReceiverController::sendMouseButton(common::MouseButton button, bool is_down) {
    if (!connected_) {
        return false;
    }

    network::MouseButton btn;
    btn.button = button;
    btn.is_down = is_down;

    auto payload = btn.serialize();
    network::Message msg(common::MessageType::MOUSE_BUTTON, payload);

    return connection_manager_->sendMessage(msg);
}

bool ReceiverController::sendMouseScroll(float delta_x, float delta_y) {
    if (!connected_) {
        return false;
    }

    network::MouseScroll scroll;
    scroll.delta_x = delta_x;
    scroll.delta_y = delta_y;

    auto payload = scroll.serialize();
    network::Message msg(common::MessageType::MOUSE_SCROLL, payload);

    return connection_manager_->sendMessage(msg);
}

bool ReceiverController::sendKeyPress(uint16_t keycode, bool is_down, uint8_t modifiers) {
    if (!connected_) {
        return false;
    }

    network::KeyboardEvent key;
    key.keycode = keycode;
    key.is_down = is_down;
    key.modifiers = modifiers;

    auto payload = key.serialize();
    network::Message msg(common::MessageType::KEYBOARD_EVENT, payload);

    return connection_manager_->sendMessage(msg);
}

void ReceiverController::onServerMessage(const network::Message& msg) {
    switch (msg.type) {
        case common::MessageType::AUTH_RESPONSE: {
            auto resp = network::AuthResponse::deserialize(msg.payload.data(), msg.payload.size());
            if (resp.success) {
                LOG_INFO("Authentication successful");
            } else {
                LOG_ERROR("Authentication failed");
                disconnect();
            }
            break;
        }

        case common::MessageType::VIDEO_CONFIG: {
            auto config = network::VideoConfig::deserialize(msg.payload.data(), msg.payload.size());
            LOG_INFO("Video config: " << config.width << "x" << config.height
                     << " @ " << static_cast<int>(config.fps) << " fps");
            decoder_->initialize(config.width, config.height);
            break;
        }

        default:
            LOG_WARNING("Unhandled message type: " << static_cast<int>(msg.type));
            break;
    }
}

void ReceiverController::onConnectionStatus(bool connected) {
    LOG_INFO("Connection status: " << (connected ? "connected" : "disconnected"));

    if (!connected) {
        connected_ = false;
    }
}

void ReceiverController::onVideoData(const uint8_t* data, size_t size) {
    // Decode received video data
    // TODO: Extract timestamp and keyframe flag from data
    decoder_->decodeFrame(data, size, 0, false);
}

void ReceiverController::onFrameDecoded(CVPixelBufferRef pixel_buffer, uint64_t timestamp) {
    if (frame_callback_) {
        frame_callback_(pixel_buffer, timestamp);
    }
}

} // namespace receiver
} // namespace gupt
