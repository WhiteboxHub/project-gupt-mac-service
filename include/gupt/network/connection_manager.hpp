#pragma once

#include "tcp_server.hpp"
#include "tcp_client.hpp"
#include "udp_socket.hpp"
#include "gupt/common/types.hpp"
#include <memory>
#include <functional>

namespace gupt {
namespace network {

class ConnectionManager {
public:
    virtual ~ConnectionManager() = default;

    virtual bool start() = 0;
    virtual void stop() = 0;
    virtual bool isConnected() const = 0;

    virtual void setMessageCallback(std::function<void(const Message&)> callback) = 0;
    virtual void setConnectionCallback(common::ConnectionCallback callback) = 0;

    virtual bool sendMessage(const Message& msg) = 0;
};

class HostConnectionManager : public ConnectionManager {
public:
    HostConnectionManager();
    ~HostConnectionManager() override;

    bool start() override;
    void stop() override;
    bool isConnected() const override;

    void setMessageCallback(std::function<void(const Message&)> callback) override;
    void setConnectionCallback(common::ConnectionCallback callback) override;

    bool sendMessage(const Message& msg) override;

    // UDP video sending
    bool sendVideoFrame(const uint8_t* data, size_t size);

private:
    void onClientMessage(int client_id, const Message& msg);
    void onClientConnect(int client_id, bool connected);

    std::unique_ptr<TCPServer> tcp_server_;
    std::unique_ptr<UDPSocket> udp_socket_;

    std::function<void(const Message&)> message_callback_;
    common::ConnectionCallback connection_callback_;

    int active_client_id_;
    std::string client_udp_host_;
    common::Port client_udp_port_;
};

class ReceiverConnectionManager : public ConnectionManager {
public:
    ReceiverConnectionManager();
    ~ReceiverConnectionManager() override;

    bool connect(const std::string& host, common::Port port);

    bool start() override;
    void stop() override;
    bool isConnected() const override;

    void setMessageCallback(std::function<void(const Message&)> callback) override;
    void setConnectionCallback(common::ConnectionCallback callback) override;

    bool sendMessage(const Message& msg) override;

    // UDP video receiving
    void startVideoReceiver(std::function<void(const uint8_t*, size_t)> callback);
    void stopVideoReceiver();

private:
    void onServerMessage(const Message& msg);
    void onConnectionStatus(bool connected);
    void videoReceiveThread();

    std::unique_ptr<TCPClient> tcp_client_;
    std::unique_ptr<UDPSocket> udp_socket_;

    std::function<void(const Message&)> message_callback_;
    common::ConnectionCallback connection_callback_;

    std::atomic<bool> video_receiver_running_;
    std::thread video_receive_thread_;
    std::function<void(const uint8_t*, size_t)> video_callback_;
};

} // namespace network
} // namespace gupt
