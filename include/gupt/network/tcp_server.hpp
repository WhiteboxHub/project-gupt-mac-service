#pragma once

#include "socket_base.hpp"
#include "message_protocol.hpp"
#include "gupt/common/types.hpp"
#include "gupt/common/thread_safe_queue.hpp"
#include <thread>
#include <atomic>
#include <memory>
#include <functional>
#include <vector>

namespace gupt {
namespace network {

class TCPConnection;

using MessageCallback = std::function<void(int client_id, const Message& msg)>;
using ClientConnectCallback = std::function<void(int client_id, bool connected)>;

class TCPServer {
public:
    TCPServer();
    ~TCPServer();

    // Start server
    bool start(common::Port port, int backlog = 5);

    // Stop server
    void stop();

    // Check if running
    bool isRunning() const { return running_; }

    // Send message to client
    bool sendMessage(int client_id, const Message& msg);

    // Broadcast message to all clients
    void broadcastMessage(const Message& msg);

    // Disconnect client
    void disconnectClient(int client_id);

    // Set callbacks
    void setMessageCallback(MessageCallback callback) { message_callback_ = callback; }
    void setClientConnectCallback(ClientConnectCallback callback) { connect_callback_ = callback; }

    // Get number of connected clients
    size_t getClientCount() const;

private:
    void acceptThread();
    void clientThread(int client_id, int client_fd, sockaddr_in client_addr);
    bool receiveMessage(int client_fd, Message& msg);

    SocketBase listen_socket_;
    std::atomic<bool> running_;
    std::atomic<int> next_client_id_;

    std::thread accept_thread_;
    std::vector<std::thread> client_threads_;

    MessageCallback message_callback_;
    ClientConnectCallback connect_callback_;

    mutable std::mutex clients_mutex_;
    std::map<int, int> clients_; // client_id -> socket_fd
};

} // namespace network
} // namespace gupt
