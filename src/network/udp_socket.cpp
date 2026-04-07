#include "gupt/network/udp_socket.hpp"
#include "gupt/common/logger.hpp"
#include <sys/socket.h>
#include <arpa/inet.h>
#include <cstring>

namespace gupt {
namespace network {

bool UDPSocket::bind(common::Port port) {
    sockfd_ = socket(AF_INET, SOCK_DGRAM, 0);
    if (!isValid()) {
        LOG_ERROR("Failed to create UDP socket");
        return false;
    }

    sockaddr_in addr{};
    addr.sin_family = AF_INET;
    addr.sin_addr.s_addr = INADDR_ANY;
    addr.sin_port = htons(port);

    if (::bind(sockfd_, (sockaddr*)&addr, sizeof(addr)) < 0) {
        LOG_ERROR("Failed to bind UDP socket to port " << port);
        return false;
    }

    LOG_INFO("UDP socket bound to port " << port);
    return true;
}

sockaddr_in UDPSocket::createAddr(const std::string& host, common::Port port) {
    sockaddr_in addr{};
    addr.sin_family = AF_INET;
    addr.sin_port = htons(port);
    inet_pton(AF_INET, host.c_str(), &addr.sin_addr);
    return addr;
}

ssize_t UDPSocket::sendTo(const uint8_t* data, size_t size,
                          const std::string& host, common::Port port) {
    auto addr = createAddr(host, port);
    return sendto(sockfd_, data, size, 0, (sockaddr*)&addr, sizeof(addr));
}

ssize_t UDPSocket::receiveFrom(uint8_t* buffer, size_t buffer_size,
                               std::string& from_host, common::Port& from_port) {
    sockaddr_in addr{};
    socklen_t addr_len = sizeof(addr);

    ssize_t received = recvfrom(sockfd_, buffer, buffer_size, 0,
                                (sockaddr*)&addr, &addr_len);

    if (received > 0) {
        char host_buf[INET_ADDRSTRLEN];
        inet_ntop(AF_INET, &addr.sin_addr, host_buf, sizeof(host_buf));
        from_host = host_buf;
        from_port = ntohs(addr.sin_port);
    }

    return received;
}

bool UDPSocket::connectTo(const std::string& host, common::Port port) {
    auto addr = createAddr(host, port);
    return ::connect(sockfd_, (sockaddr*)&addr, sizeof(addr)) == 0;
}

ssize_t UDPSocket::send(const uint8_t* data, size_t size) {
    return ::send(sockfd_, data, size, 0);
}

ssize_t UDPSocket::receive(uint8_t* buffer, size_t buffer_size) {
    return recv(sockfd_, buffer, buffer_size, 0);
}

} // namespace network
} // namespace gupt
