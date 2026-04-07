#include "gupt/network/tcp_server.hpp"
#include "gupt/common/logger.hpp"
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <unistd.h>

namespace gupt {
namespace network {

TCPServer::TCPServer()
    : running_(false)
    , next_client_id_(1) {
}

TCPServer::~TCPServer() {
    stop();
}

bool TCPServer::start(common::Port port, int backlog) {
    if (running_) {
        LOG_WARNING("Server already running");
        return false;
    }

    // Create socket
    listen_socket_.sockfd_ = socket(AF_INET, SOCK_STREAM, 0);
    if (!listen_socket_.isValid()) {
        LOG_ERROR("Failed to create listen socket");
        return false;
    }

    // Set socket options
    listen_socket_.setReuseAddr(true);
    listen_socket_.setReusePort(true);

    // Bind
    sockaddr_in addr{};
    addr.sin_family = AF_INET;
    addr.sin_addr.s_addr = INADDR_ANY;
    addr.sin_port = htons(port);

    if (bind(listen_socket_.getFd(), (sockaddr*)&addr, sizeof(addr)) < 0) {
        LOG_ERROR("Failed to bind to port " << port);
        return false;
    }

    // Listen
    if (listen(listen_socket_.getFd(), backlog) < 0) {
        LOG_ERROR("Failed to listen on socket");
        return false;
    }

    running_ = true;
    accept_thread_ = std::thread(&TCPServer::acceptThread, this);

    LOG_INFO("TCP Server started on port " << port);
    return true;
}

void TCPServer::stop() {
    if (!running_) {
        return;
    }

    running_ = false;

    // Close listen socket to unblock accept()
    listen_socket_.close();

    // Wait for accept thread
    if (accept_thread_.joinable()) {
        accept_thread_.join();
    }

    // Close all client connections
    {
        std::lock_guard<std::mutex> lock(clients_mutex_);
        for (auto& [client_id, fd] : clients_) {
            ::close(fd);
        }
        clients_.clear();
    }

    // Wait for client threads
    for (auto& thread : client_threads_) {
        if (thread.joinable()) {
            thread.join();
        }
    }
    client_threads_.clear();

    LOG_INFO("TCP Server stopped");
}

void TCPServer::acceptThread() {
    while (running_) {
        sockaddr_in client_addr{};
        socklen_t addr_len = sizeof(client_addr);

        int client_fd = accept(listen_socket_.getFd(), (sockaddr*)&client_addr, &addr_len);
        if (client_fd < 0) {
            if (running_) {
                LOG_ERROR("Accept failed");
            }
            break;
        }

        int client_id = next_client_id_++;

        {
            std::lock_guard<std::mutex> lock(clients_mutex_);
            clients_[client_id] = client_fd;
        }

        LOG_INFO("Client connected: " << inet_ntoa(client_addr.sin_addr)
                 << ":" << ntohs(client_addr.sin_port)
                 << " (ID: " << client_id << ")");

        // Spawn client thread
        client_threads_.emplace_back(&TCPServer::clientThread, this,
                                     client_id, client_fd, client_addr);

        if (connect_callback_) {
            connect_callback_(client_id, true);
        }
    }
}

void TCPServer::clientThread(int client_id, int client_fd, sockaddr_in client_addr) {
    while (running_) {
        Message msg;
        if (!receiveMessage(client_fd, msg)) {
            break;
        }

        if (message_callback_) {
            message_callback_(client_id, msg);
        }
    }

    // Client disconnected
    {
        std::lock_guard<std::mutex> lock(clients_mutex_);
        clients_.erase(client_id);
    }

    ::close(client_fd);

    LOG_INFO("Client disconnected (ID: " << client_id << ")");

    if (connect_callback_) {
        connect_callback_(client_id, false);
    }
}

bool TCPServer::receiveMessage(int client_fd, Message& msg) {
    // Read header
    uint8_t header_buf[MessageHeader::SIZE];
    ssize_t received = 0;

    while (received < MessageHeader::SIZE) {
        ssize_t n = recv(client_fd, header_buf + received,
                        MessageHeader::SIZE - received, 0);
        if (n <= 0) {
            return false;
        }
        received += n;
    }

    // Parse header to get payload size
    uint32_t magic = MessageProtocol::readUint32(&header_buf[0]);
    if (!MessageProtocol::validateMagic(magic)) {
        LOG_ERROR("Invalid magic in message header");
        return false;
    }

    uint32_t payload_size = MessageProtocol::readUint32(&header_buf[6]);

    // Read payload
    std::vector<uint8_t> full_msg(MessageHeader::SIZE + payload_size);
    std::memcpy(full_msg.data(), header_buf, MessageHeader::SIZE);

    if (payload_size > 0) {
        received = 0;
        while (received < static_cast<ssize_t>(payload_size)) {
            ssize_t n = recv(client_fd, full_msg.data() + MessageHeader::SIZE + received,
                            payload_size - received, 0);
            if (n <= 0) {
                return false;
            }
            received += n;
        }
    }

    return MessageProtocol::deserialize(full_msg.data(), full_msg.size(), msg);
}

bool TCPServer::sendMessage(int client_id, const Message& msg) {
    std::lock_guard<std::mutex> lock(clients_mutex_);

    auto it = clients_.find(client_id);
    if (it == clients_.end()) {
        LOG_WARNING("Client not found: " << client_id);
        return false;
    }

    auto data = MessageProtocol::serialize(msg);
    ssize_t sent = 0;

    while (sent < static_cast<ssize_t>(data.size())) {
        ssize_t n = send(it->second, data.data() + sent, data.size() - sent, 0);
        if (n < 0) {
            LOG_ERROR("Failed to send message to client " << client_id);
            return false;
        }
        sent += n;
    }

    return true;
}

void TCPServer::broadcastMessage(const Message& msg) {
    std::lock_guard<std::mutex> lock(clients_mutex_);

    auto data = MessageProtocol::serialize(msg);

    for (auto& [client_id, fd] : clients_) {
        ssize_t sent = 0;
        while (sent < static_cast<ssize_t>(data.size())) {
            ssize_t n = send(fd, data.data() + sent, data.size() - sent, 0);
            if (n < 0) {
                LOG_ERROR("Failed to broadcast to client " << client_id);
                break;
            }
            sent += n;
        }
    }
}

void TCPServer::disconnectClient(int client_id) {
    std::lock_guard<std::mutex> lock(clients_mutex_);

    auto it = clients_.find(client_id);
    if (it != clients_.end()) {
        ::close(it->second);
        clients_.erase(it);
        LOG_INFO("Disconnected client " << client_id);
    }
}

size_t TCPServer::getClientCount() const {
    std::lock_guard<std::mutex> lock(clients_mutex_);
    return clients_.size();
}

} // namespace network
} // namespace gupt
