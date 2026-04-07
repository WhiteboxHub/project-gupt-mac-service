#pragma once

#include "socket_base.hpp"
#include "message_protocol.hpp"
#include "gupt/common/types.hpp"
#include <thread>
#include <atomic>
#include <functional>

namespace gupt {
namespace network {

using ClientMessageCallback = std::function<void(const Message& msg)>;
using ConnectionStatusCallback = std::function<void(bool connected)>;

class TCPClient {
public:
    TCPClient();
    ~TCPClient();

    // Connect to server
    bool connect(const std::string& host, common::Port port, int timeout_ms = 5000);

    // Disconnect
    void disconnect();

    // Check if connected
    bool isConnected() const { return connected_; }

    // Send message
    bool sendMessage(const Message& msg);

    // Set callbacks
    void setMessageCallback(ClientMessageCallback callback) { message_callback_ = callback; }
    void setConnectionStatusCallback(ConnectionStatusCallback callback) { status_callback_ = callback; }

private:
    void receiveThread();
    bool receiveMessage(Message& msg);

    SocketBase socket_;
    std::atomic<bool> connected_;
    std::thread receive_thread_;

    ClientMessageCallback message_callback_;
    ConnectionStatusCallback status_callback_;
};

} // namespace network
} // namespace gupt
