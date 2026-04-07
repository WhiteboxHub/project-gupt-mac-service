#pragma once

#include "gupt/common/types.hpp"
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <unistd.h>
#include <fcntl.h>

namespace gupt {
namespace network {

class SocketBase {
public:
    SocketBase() : sockfd_(-1) {}
    virtual ~SocketBase() { close(); }

    // Non-copyable
    SocketBase(const SocketBase&) = delete;
    SocketBase& operator=(const SocketBase&) = delete;

    // Movable
    SocketBase(SocketBase&& other) noexcept : sockfd_(other.sockfd_) {
        other.sockfd_ = -1;
    }

    SocketBase& operator=(SocketBase&& other) noexcept {
        if (this != &other) {
            close();
            sockfd_ = other.sockfd_;
            other.sockfd_ = -1;
        }
        return *this;
    }

    // Close socket
    void close() {
        if (sockfd_ >= 0) {
            ::close(sockfd_);
            sockfd_ = -1;
        }
    }

    // Check if valid
    bool isValid() const { return sockfd_ >= 0; }

    // Get socket descriptor
    int getFd() const { return sockfd_; }

    // Set non-blocking mode
    bool setNonBlocking(bool enable);

    // Set socket options
    bool setReuseAddr(bool enable);
    bool setReusePort(bool enable);
    bool setRecvBufferSize(size_t size);
    bool setSendBufferSize(size_t size);
    bool setRecvTimeout(int timeout_ms);
    bool setSendTimeout(int timeout_ms);

protected:
    int sockfd_;

    bool setSockOpt(int level, int optname, const void* optval, socklen_t optlen);
};

} // namespace network
} // namespace gupt
