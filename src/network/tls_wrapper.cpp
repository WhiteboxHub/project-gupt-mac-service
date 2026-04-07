#include "gupt/network/tls_wrapper.hpp"
#include "gupt/common/logger.hpp"

namespace gupt {
namespace network {

// TLSContext Implementation
TLSContext::TLSContext() : ctx_(nullptr), initialized_(false) {
    SSL_library_init();
    SSL_load_error_strings();
    OpenSSL_add_all_algorithms();
}

TLSContext::~TLSContext() {
    if (ctx_) {
        SSL_CTX_free(ctx_);
    }
}

bool TLSContext::initServer(const std::string& cert_file, const std::string& key_file) {
    const SSL_METHOD* method = TLS_server_method();
    ctx_ = SSL_CTX_new(method);

    if (!ctx_) {
        LOG_ERROR("Failed to create SSL context");
        return false;
    }

    if (SSL_CTX_use_certificate_file(ctx_, cert_file.c_str(), SSL_FILETYPE_PEM) <= 0) {
        LOG_ERROR("Failed to load certificate");
        return false;
    }

    if (SSL_CTX_use_PrivateKey_file(ctx_, key_file.c_str(), SSL_FILETYPE_PEM) <= 0) {
        LOG_ERROR("Failed to load private key");
        return false;
    }

    initialized_ = true;
    return true;
}

bool TLSContext::initClient() {
    const SSL_METHOD* method = TLS_client_method();
    ctx_ = SSL_CTX_new(method);

    if (!ctx_) {
        LOG_ERROR("Failed to create SSL context");
        return false;
    }

    initialized_ = true;
    return true;
}

// TLSSocket Implementation
TLSSocket::TLSSocket(TLSContext& context, int socket_fd)
    : ssl_(nullptr), connected_(false) {
    ssl_ = SSL_new(context.getContext());
    if (ssl_) {
        SSL_set_fd(ssl_, socket_fd);
    }
}

TLSSocket::~TLSSocket() {
    shutdown();
    if (ssl_) {
        SSL_free(ssl_);
    }
}

bool TLSSocket::accept() {
    if (!ssl_) {
        return false;
    }

    if (SSL_accept(ssl_) <= 0) {
        LOG_ERROR("SSL accept failed");
        return false;
    }

    connected_ = true;
    return true;
}

bool TLSSocket::connect() {
    if (!ssl_) {
        return false;
    }

    if (SSL_connect(ssl_) <= 0) {
        LOG_ERROR("SSL connect failed");
        return false;
    }

    connected_ = true;
    return true;
}

ssize_t TLSSocket::send(const void* data, size_t size) {
    if (!connected_) {
        return -1;
    }
    return SSL_write(ssl_, data, static_cast<int>(size));
}

ssize_t TLSSocket::receive(void* buffer, size_t size) {
    if (!connected_) {
        return -1;
    }
    return SSL_read(ssl_, buffer, static_cast<int>(size));
}

void TLSSocket::shutdown() {
    if (connected_ && ssl_) {
        SSL_shutdown(ssl_);
        connected_ = false;
    }
}

} // namespace network
} // namespace gupt
