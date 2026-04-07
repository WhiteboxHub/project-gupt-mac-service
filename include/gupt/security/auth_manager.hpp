#pragma once

#include "password_hash.hpp"
#include <string>
#include <map>
#include <mutex>
#include <chrono>

namespace gupt {
namespace security {

struct Session {
    std::array<uint8_t, 32> token;
    std::chrono::steady_clock::time_point created;
    std::chrono::steady_clock::time_point expires;
    int client_id;
};

class AuthManager {
public:
    AuthManager();

    // Set server password
    void setPassword(const std::string& password);

    // Authenticate client
    bool authenticate(int client_id, const std::string& password);

    // Create session
    Session createSession(int client_id);

    // Validate session
    bool validateSession(const std::array<uint8_t, 32>& token);

    // Revoke session
    void revokeSession(int client_id);

    // Check if password is set
    bool hasPassword() const;

private:
    std::string password_;
    std::string salt_;
    PasswordHash::Hash password_hash_;

    std::map<int, Session> sessions_; // client_id -> session
    mutable std::mutex mutex_;

    int session_duration_minutes_ = 60;

    std::array<uint8_t, 32> generateToken();
};

} // namespace security
} // namespace gupt
