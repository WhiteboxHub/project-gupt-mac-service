#pragma once

#include <openssl/ssl.h>
#include <openssl/err.h>
#include <string>
#include <memory>

namespace gupt {
namespace network {

class TLSContext {
public:
    TLSContext();
    ~TLSContext();

    // Initialize as server
    bool initServer(const std::string& cert_file, const std::string& key_file);

    // Initialize as client
    bool initClient();

    // Get SSL context
    SSL_CTX* getContext() { return ctx_; }

private:
    SSL_CTX* ctx_;
    bool initialized_;
};

class TLSSocket {
public:
    TLSSocket(TLSContext& context, int socket_fd);
    ~TLSSocket();

    // Accept SSL connection (server side)
    bool accept();

    // Connect SSL (client side)
    bool connect();

    // Send data
    ssize_t send(const void* data, size_t size);

    // Receive data
    ssize_t receive(void* buffer, size_t size);

    // Shutdown SSL connection
    void shutdown();

    // Check if connected
    bool isConnected() const { return ssl_ != nullptr; }

private:
    SSL* ssl_;
    bool connected_;
};

} // namespace network
} // namespace gupt
