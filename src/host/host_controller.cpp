#include "host_controller.hpp"
#include "gupt/common/logger.hpp"
#include "gupt/common/config.hpp"
#include "gupt/network/message_protocol.hpp"
#include <sys/socket.h>
#include <ifaddrs.h>
#include <arpa/inet.h>

namespace gupt {
namespace host {

HostController::HostController()
    : connection_manager_(std::make_unique<network::HostConnectionManager>())
    , capture_manager_(std::make_unique<capture::ScreenCaptureManager>())
    , encoder_(std::make_unique<codec::VideoEncoder>())
    , input_injector_(std::make_unique<input::InputInjector>())
    , auth_manager_(std::make_unique<security::AuthManager>())
    , running_(false)
    , client_connected_(false) {
}

HostController::~HostController() {
    stop();
}

bool HostController::start() {
    if (running_) {
        LOG_WARNING("Host controller already running");
        return false;
    }

    LOG_INFO("Starting host controller");

    // Initialize input injector
    if (!input_injector_->initialize()) {
        LOG_ERROR("Failed to initialize input injector");
        return false;
    }

    // Initialize screen capture
    if (!capture_manager_->initialize()) {
        LOG_ERROR("Failed to initialize screen capture");
        return false;
    }

    // Initialize video encoder
    codec::CompressionSettings settings;
    auto& config = common::Config::instance();
    settings.width = config.video().width;
    settings.height = config.video().height;
    settings.fps = config.video().fps;
    settings.bitrate = config.video().bitrate;

    if (!encoder_->initialize(settings)) {
        LOG_ERROR("Failed to initialize video encoder");
        return false;
    }

    // Set encoder callback
    encoder_->setCallback([this](const codec::EncodedFrame& frame) {
        onFrameEncoded(frame);
    });

    // Set connection callbacks
    connection_manager_->setMessageCallback([this](const network::Message& msg) {
        onClientMessage(msg);
    });

    connection_manager_->setConnectionCallback([this](bool connected) {
        onClientConnection(connected);
    });

    // Start network server
    if (!connection_manager_->start()) {
        LOG_ERROR("Failed to start connection manager");
        return false;
    }

    running_ = true;
    LOG_INFO("Host controller started successfully");
    return true;
}

void HostController::stop() {
    if (!running_) {
        return;
    }

    LOG_INFO("Stopping host controller");

    capture_manager_->stopCapture();
    encoder_->shutdown();
    connection_manager_->stop();

    running_ = false;
    client_connected_ = false;

    LOG_INFO("Host controller stopped");
}

void HostController::setPassword(const std::string& password) {
    auth_manager_->setPassword(password);
}

std::string HostController::getIPAddress() const {
    struct ifaddrs *interfaces = nullptr;
    struct ifaddrs *temp_addr = nullptr;
    std::string address = "0.0.0.0";

    if (getifaddrs(&interfaces) == 0) {
        temp_addr = interfaces;

        while (temp_addr != nullptr) {
            if (temp_addr->ifa_addr->sa_family == AF_INET) {
                // Check if not loopback
                if (strcmp(temp_addr->ifa_name, "lo0") != 0) {
                    void *addr_ptr = &((struct sockaddr_in *)temp_addr->ifa_addr)->sin_addr;
                    char buffer[INET_ADDRSTRLEN];
                    inet_ntop(AF_INET, addr_ptr, buffer, INET_ADDRSTRLEN);
                    address = buffer;
                    break;
                }
            }
            temp_addr = temp_addr->ifa_next;
        }
        freeifaddrs(interfaces);
    }

    return address;
}

common::Port HostController::getPort() const {
    return common::Config::instance().network().control_port;
}

void HostController::onClientMessage(const network::Message& msg) {
    using namespace network;

    switch (msg.type) {
        case common::MessageType::AUTH_REQUEST: {
            auto req = AuthRequest::deserialize(msg.payload.data(), msg.payload.size());
            // TODO: Authenticate client
            LOG_INFO("Authentication request received");

            // Start streaming after successful auth
            if (!client_connected_) {
                capture_manager_->startCapture([this](const capture::FrameBuffer& frame) {
                    onFrameCaptured(frame);
                });
                client_connected_ = true;
            }
            break;
        }

        case common::MessageType::MOUSE_MOVE: {
            auto move = MouseMove::deserialize(msg.payload.data(), msg.payload.size());
            input_injector_->injectMouseMove(move.x, move.y);
            break;
        }

        case common::MessageType::MOUSE_BUTTON: {
            auto btn = MouseButton::deserialize(msg.payload.data(), msg.payload.size());
            input_injector_->injectMouseButton(btn.button, btn.is_down);
            break;
        }

        case common::MessageType::MOUSE_SCROLL: {
            auto scroll = MouseScroll::deserialize(msg.payload.data(), msg.payload.size());
            input_injector_->injectMouseScroll(scroll.delta_x, scroll.delta_y);
            break;
        }

        case common::MessageType::KEYBOARD_EVENT: {
            auto key = KeyboardEvent::deserialize(msg.payload.data(), msg.payload.size());
            input_injector_->injectKeyPress(key.keycode, key.is_down, key.modifiers);
            break;
        }

        default:
            LOG_WARNING("Unknown message type: " << static_cast<int>(msg.type));
            break;
    }
}

void HostController::onClientConnection(bool connected) {
    LOG_INFO("Client " << (connected ? "connected" : "disconnected"));

    if (!connected) {
        capture_manager_->stopCapture();
        client_connected_ = false;
    }
}

void HostController::onFrameCaptured(const capture::FrameBuffer& frame) {
    if (!frame.isValid()) {
        return;
    }

    // Encode frame
    encoder_->encodeFrame(frame.getPixelBuffer(), frame.getTimestamp());
}

void HostController::onFrameEncoded(const codec::EncodedFrame& frame) {
    if (!client_connected_) {
        return;
    }

    // Send encoded frame via network
    network::VideoFrame vf;
    vf.timestamp = frame.timestamp;
    vf.frame_number = 0; // TODO: track frame numbers
    vf.width = frame.width;
    vf.height = frame.height;
    vf.is_keyframe = frame.is_keyframe;
    vf.data = frame.data;

    auto payload = vf.serialize();
    network::Message msg(common::MessageType::VIDEO_FRAME, payload);

    // For UDP, send raw frame data
    connection_manager_->sendVideoFrame(frame.data.data(), frame.data.size());
}

} // namespace host
} // namespace gupt
