#include "gupt/network/socket_base.hpp"
#include "gupt/common/logger.hpp"
#include <fcntl.h>

namespace gupt {
namespace network {

bool SocketBase::setNonBlocking(bool enable) {
    int flags = fcntl(sockfd_, F_GETFL, 0);
    if (flags < 0) {
        LOG_ERROR("Failed to get socket flags");
        return false;
    }

    if (enable) {
        flags |= O_NONBLOCK;
    } else {
        flags &= ~O_NONBLOCK;
    }

    if (fcntl(sockfd_, F_SETFL, flags) < 0) {
        LOG_ERROR("Failed to set non-blocking mode");
        return false;
    }

    return true;
}

bool SocketBase::setReuseAddr(bool enable) {
    int opt = enable ? 1 : 0;
    return setSockOpt(SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt));
}

bool SocketBase::setReusePort(bool enable) {
    int opt = enable ? 1 : 0;
    return setSockOpt(SOL_SOCKET, SO_REUSEPORT, &opt, sizeof(opt));
}

bool SocketBase::setRecvBufferSize(size_t size) {
    int buf_size = static_cast<int>(size);
    return setSockOpt(SOL_SOCKET, SO_RCVBUF, &buf_size, sizeof(buf_size));
}

bool SocketBase::setSendBufferSize(size_t size) {
    int buf_size = static_cast<int>(size);
    return setSockOpt(SOL_SOCKET, SO_SNDBUF, &buf_size, sizeof(buf_size));
}

bool SocketBase::setRecvTimeout(int timeout_ms) {
    struct timeval tv;
    tv.tv_sec = timeout_ms / 1000;
    tv.tv_usec = (timeout_ms % 1000) * 1000;
    return setSockOpt(SOL_SOCKET, SO_RCVTIMEO, &tv, sizeof(tv));
}

bool SocketBase::setSendTimeout(int timeout_ms) {
    struct timeval tv;
    tv.tv_sec = timeout_ms / 1000;
    tv.tv_usec = (timeout_ms % 1000) * 1000;
    return setSockOpt(SOL_SOCKET, SO_SNDTIMEO, &tv, sizeof(tv));
}

bool SocketBase::setSockOpt(int level, int optname, const void* optval, socklen_t optlen) {
    if (setsockopt(sockfd_, level, optname, optval, optlen) < 0) {
        LOG_ERROR("Failed to set socket option");
        return false;
    }
    return true;
}

} // namespace network
} // namespace gupt
