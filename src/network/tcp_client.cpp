#include "gupt/network/tcp_client.hpp"
#include "gupt/common/logger.hpp"
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <unistd.h>
#include <poll.h>

namespace gupt {
namespace network {

TCPClient::TCPClient() : connected_(false) {}

TCPClient::~TCPClient() {
    disconnect();
}

bool TCPClient::connect(const std::string& host, common::Port port, int timeout_ms) {
    if (connected_) {
        LOG_WARNING("Already connected");
        return false;
    }

    socket_.sockfd_ = socket(AF_INET, SOCK_STREAM, 0);
    if (!socket_.isValid()) {
        LOG_ERROR("Failed to create socket");
        return false;
    }

    sockaddr_in addr{};
    addr.sin_family = AF_INET;
    addr.sin_port = htons(port);

    if (inet_pton(AF_INET, host.c_str(), &addr.sin_addr) <= 0) {
        LOG_ERROR("Invalid address: " << host);
        return false;
    }

    // Set non-blocking for timeout
    socket_.setNonBlocking(true);

    int result = ::connect(socket_.getFd(), (sockaddr*)&addr, sizeof(addr));
    if (result < 0 && errno != EINPROGRESS) {
        LOG_ERROR("Connection failed");
        return false;
    }

    // Wait for connection with timeout
    pollfd pfd{};
    pfd.fd = socket_.getFd();
    pfd.events = POLLOUT;

    int poll_result = poll(&pfd, 1, timeout_ms);
    if (poll_result <= 0) {
        LOG_ERROR("Connection timeout");
        return false;
    }

    // Check for errors
    int error = 0;
    socklen_t len = sizeof(error);
    if (getsockopt(socket_.getFd(), SOL_SOCKET, SO_ERROR, &error, &len) < 0 || error != 0) {
        LOG_ERROR("Connection failed with error: " << error);
        return false;
    }

    // Set back to blocking
    socket_.setNonBlocking(false);

    connected_ = true;
    receive_thread_ = std::thread(&TCPClient::receiveThread, this);

    if (status_callback_) {
        status_callback_(true);
    }

    LOG_INFO("Connected to " << host << ":" << port);
    return true;
}

void TCPClient::disconnect() {
    if (!connected_) {
        return;
    }

    connected_ = false;
    socket_.close();

    if (receive_thread_.joinable()) {
        receive_thread_.join();
    }

    if (status_callback_) {
        status_callback_(false);
    }

    LOG_INFO("Disconnected");
}

void TCPClient::receiveThread() {
    while (connected_) {
        Message msg;
        if (!receiveMessage(msg)) {
            break;
        }

        if (message_callback_) {
            message_callback_(msg);
        }
    }

    connected_ = false;
}

bool TCPClient::receiveMessage(Message& msg) {
    // Read header
    uint8_t header_buf[MessageHeader::SIZE];
    ssize_t received = 0;

    while (received < MessageHeader::SIZE) {
        ssize_t n = recv(socket_.getFd(), header_buf + received,
                        MessageHeader::SIZE - received, 0);
        if (n <= 0) {
            return false;
        }
        received += n;
    }

    uint32_t magic = MessageProtocol::readUint32(&header_buf[0]);
    if (!MessageProtocol::validateMagic(magic)) {
        LOG_ERROR("Invalid magic");
        return false;
    }

    uint32_t payload_size = MessageProtocol::readUint32(&header_buf[6]);

    // Read full message
    std::vector<uint8_t> full_msg(MessageHeader::SIZE + payload_size);
    std::memcpy(full_msg.data(), header_buf, MessageHeader::SIZE);

    if (payload_size > 0) {
        received = 0;
        while (received < static_cast<ssize_t>(payload_size)) {
            ssize_t n = recv(socket_.getFd(), full_msg.data() + MessageHeader::SIZE + received,
                            payload_size - received, 0);
            if (n <= 0) {
                return false;
            }
            received += n;
        }
    }

    return MessageProtocol::deserialize(full_msg.data(), full_msg.size(), msg);
}

bool TCPClient::sendMessage(const Message& msg) {
    if (!connected_) {
        LOG_ERROR("Not connected");
        return false;
    }

    auto data = MessageProtocol::serialize(msg);
    ssize_t sent = 0;

    while (sent < static_cast<ssize_t>(data.size())) {
        ssize_t n = send(socket_.getFd(), data.data() + sent, data.size() - sent, 0);
        if (n < 0) {
            LOG_ERROR("Send failed");
            return false;
        }
        sent += n;
    }

    return true;
}

} // namespace network
} // namespace gupt
