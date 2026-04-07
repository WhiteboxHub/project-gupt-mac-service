#include "gupt/network/connection_manager.hpp"
#include "gupt/common/logger.hpp"
#include "gupt/common/config.hpp"

namespace gupt {
namespace network {

// HostConnectionManager Implementation
HostConnectionManager::HostConnectionManager()
    : tcp_server_(std::make_unique<TCPServer>())
    , udp_socket_(std::make_unique<UDPSocket>())
    , active_client_id_(-1)
    , client_udp_port_(0) {
}

HostConnectionManager::~HostConnectionManager() {
    stop();
}

bool HostConnectionManager::start() {
    auto& config = common::Config::instance();

    // Start TCP server
    tcp_server_->setMessageCallback([this](int id, const Message& msg) {
        onClientMessage(id, msg);
    });

    tcp_server_->setClientConnectCallback([this](int id, bool connected) {
        onClientConnect(id, connected);
    });

    if (!tcp_server_->start(config.network().control_port)) {
        LOG_ERROR("Failed to start TCP server");
        return false;
    }

    // Bind UDP socket
    if (config.network().use_udp) {
        if (!udp_socket_->bind(config.network().video_port)) {
            LOG_ERROR("Failed to bind UDP socket");
            return false;
        }
    }

    LOG_INFO("Host connection manager started");
    return true;
}

void HostConnectionManager::stop() {
    tcp_server_->stop();
    udp_socket_->close();
    LOG_INFO("Host connection manager stopped");
}

bool HostConnectionManager::isConnected() const {
    return active_client_id_ >= 0;
}

void HostConnectionManager::setMessageCallback(std::function<void(const Message&)> callback) {
    message_callback_ = callback;
}

void HostConnectionManager::setConnectionCallback(common::ConnectionCallback callback) {
    connection_callback_ = callback;
}

bool HostConnectionManager::sendMessage(const Message& msg) {
    if (active_client_id_ < 0) {
        return false;
    }
    return tcp_server_->sendMessage(active_client_id_, msg);
}

bool HostConnectionManager::sendVideoFrame(const uint8_t* data, size_t size) {
    if (!isConnected() || client_udp_host_.empty()) {
        return false;
    }
    return udp_socket_->sendTo(data, size, client_udp_host_, client_udp_port_) > 0;
}

void HostConnectionManager::onClientMessage(int client_id, const Message& msg) {
    if (message_callback_) {
        message_callback_(msg);
    }
}

void HostConnectionManager::onClientConnect(int client_id, bool connected) {
    if (connected) {
        active_client_id_ = client_id;
        client_udp_host_ = "127.0.0.1"; // Will be updated by client message
        client_udp_port_ = common::Config::instance().network().video_port + 1;
    } else {
        if (active_client_id_ == client_id) {
            active_client_id_ = -1;
            client_udp_host_.clear();
        }
    }

    if (connection_callback_) {
        connection_callback_(connected);
    }
}

// ReceiverConnectionManager Implementation
ReceiverConnectionManager::ReceiverConnectionManager()
    : tcp_client_(std::make_unique<TCPClient>())
    , udp_socket_(std::make_unique<UDPSocket>())
    , video_receiver_running_(false) {
}

ReceiverConnectionManager::~ReceiverConnectionManager() {
    stop();
}

bool ReceiverConnectionManager::connect(const std::string& host, common::Port port) {
    tcp_client_->setMessageCallback([this](const Message& msg) {
        onServerMessage(msg);
    });

    tcp_client_->setConnectionStatusCallback([this](bool connected) {
        onConnectionStatus(connected);
    });

    return tcp_client_->connect(host, port);
}

bool ReceiverConnectionManager::start() {
    // Started by connect()
    return isConnected();
}

void ReceiverConnectionManager::stop() {
    stopVideoReceiver();
    tcp_client_->disconnect();
    udp_socket_->close();
    LOG_INFO("Receiver connection manager stopped");
}

bool ReceiverConnectionManager::isConnected() const {
    return tcp_client_->isConnected();
}

void ReceiverConnectionManager::setMessageCallback(std::function<void(const Message&)> callback) {
    message_callback_ = callback;
}

void ReceiverConnectionManager::setConnectionCallback(common::ConnectionCallback callback) {
    connection_callback_ = callback;
}

bool ReceiverConnectionManager::sendMessage(const Message& msg) {
    return tcp_client_->sendMessage(msg);
}

void ReceiverConnectionManager::startVideoReceiver(std::function<void(const uint8_t*, size_t)> callback) {
    if (video_receiver_running_) {
        return;
    }

    video_callback_ = callback;

    // Bind UDP socket
    auto port = common::Config::instance().network().video_port + 1;
    if (!udp_socket_->bind(port)) {
        LOG_ERROR("Failed to bind UDP socket for video");
        return;
    }

    video_receiver_running_ = true;
    video_receive_thread_ = std::thread(&ReceiverConnectionManager::videoReceiveThread, this);
    LOG_INFO("Video receiver started");
}

void ReceiverConnectionManager::stopVideoReceiver() {
    if (!video_receiver_running_) {
        return;
    }

    video_receiver_running_ = false;

    if (video_receive_thread_.joinable()) {
        video_receive_thread_.join();
    }

    LOG_INFO("Video receiver stopped");
}

void ReceiverConnectionManager::videoReceiveThread() {
    std::vector<uint8_t> buffer(65536); // 64KB buffer

    udp_socket_->setRecvTimeout(1000); // 1 second timeout

    while (video_receiver_running_) {
        std::string from_host;
        common::Port from_port;

        ssize_t received = udp_socket_->receiveFrom(buffer.data(), buffer.size(),
                                                    from_host, from_port);

        if (received > 0 && video_callback_) {
            video_callback_(buffer.data(), static_cast<size_t>(received));
        }
    }
}

void ReceiverConnectionManager::onServerMessage(const Message& msg) {
    if (message_callback_) {
        message_callback_(msg);
    }
}

void ReceiverConnectionManager::onConnectionStatus(bool connected) {
    if (connection_callback_) {
        connection_callback_(connected);
    }
}

} // namespace network
} // namespace gupt
