#pragma once

#include "socket_base.hpp"
#include "gupt/common/types.hpp"
#include <string>
#include <netinet/in.h>

namespace gupt {
namespace network {

class UDPSocket : public SocketBase {
public:
    UDPSocket() = default;
    ~UDPSocket() = default;

    // Create and bind socket
    bool bind(common::Port port);

    // Send data to address
    ssize_t sendTo(const uint8_t* data, size_t size,
                   const std::string& host, common::Port port);

    // Receive data from address
    ssize_t receiveFrom(uint8_t* buffer, size_t buffer_size,
                       std::string& from_host, common::Port& from_port);

    // Connect to remote address (filters received packets)
    bool connectTo(const std::string& host, common::Port port);

    // Send on connected socket
    ssize_t send(const uint8_t* data, size_t size);

    // Receive on connected socket
    ssize_t receive(uint8_t* buffer, size_t buffer_size);

private:
    sockaddr_in createAddr(const std::string& host, common::Port port);
};

} // namespace network
} // namespace gupt
