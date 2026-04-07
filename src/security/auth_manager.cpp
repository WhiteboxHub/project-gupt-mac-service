#include "gupt/security/auth_manager.hpp"
#include "gupt/common/logger.hpp"
#include <openssl/rand.h>

namespace gupt {
namespace security {

AuthManager::AuthManager() {
    salt_ = PasswordHash::generateSalt();
}

void AuthManager::setPassword(const std::string& password) {
    std::lock_guard<std::mutex> lock(mutex_);
    password_ = password;
    password_hash_ = PasswordHash::hashPassword(password, salt_);
    LOG_INFO("Password set for authentication");
}

bool AuthManager::authenticate(int client_id, const std::string& password) {
    std::lock_guard<std::mutex> lock(mutex_);

    if (password_.empty()) {
        LOG_WARNING("No password configured");
        return false;
    }

    bool valid = PasswordHash::verifyPassword(password, password_hash_, salt_);

    if (valid) {
        LOG_INFO("Client " << client_id << " authenticated successfully");
    } else {
        LOG_WARNING("Client " << client_id << " authentication failed");
    }

    return valid;
}

Session AuthManager::createSession(int client_id) {
    std::lock_guard<std::mutex> lock(mutex_);

    Session session;
    session.token = generateToken();
    session.client_id = client_id;
    session.created = std::chrono::steady_clock::now();
    session.expires = session.created +
                     std::chrono::minutes(session_duration_minutes_);

    sessions_[client_id] = session;

    LOG_INFO("Session created for client " << client_id);
    return session;
}

bool AuthManager::validateSession(const std::array<uint8_t, 32>& token) {
    std::lock_guard<std::mutex> lock(mutex_);

    auto now = std::chrono::steady_clock::now();

    for (const auto& [client_id, session] : sessions_) {
        if (session.token == token) {
            if (now < session.expires) {
                return true;
            } else {
                LOG_INFO("Session expired for client " << client_id);
                return false;
            }
        }
    }

    return false;
}

void AuthManager::revokeSession(int client_id) {
    std::lock_guard<std::mutex> lock(mutex_);
    sessions_.erase(client_id);
    LOG_INFO("Session revoked for client " << client_id);
}

bool AuthManager::hasPassword() const {
    std::lock_guard<std::mutex> lock(mutex_);
    return !password_.empty();
}

std::array<uint8_t, 32> AuthManager::generateToken() {
    std::array<uint8_t, 32> token;
    RAND_bytes(token.data(), static_cast<int>(token.size()));
    return token;
}

} // namespace security
} // namespace gupt
