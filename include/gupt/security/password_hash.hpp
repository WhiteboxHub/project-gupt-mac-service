#pragma once

#include <string>
#include <array>
#include <cstdint>

namespace gupt {
namespace security {

class PasswordHash {
public:
    // SHA-256 hash
    using Hash = std::array<uint8_t, 32>;

    // Hash password with salt
    static Hash hashPassword(const std::string& password, const std::string& salt = "");

    // Verify password against hash
    static bool verifyPassword(const std::string& password, const Hash& hash,
                              const std::string& salt = "");

    // Generate random salt
    static std::string generateSalt(size_t length = 16);

    // Convert hash to hex string
    static std::string hashToHex(const Hash& hash);

    // Convert hex string to hash
    static Hash hexToHash(const std::string& hex);
};

} // namespace security
} // namespace gupt
