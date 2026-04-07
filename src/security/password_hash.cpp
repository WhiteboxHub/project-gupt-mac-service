#include "gupt/security/password_hash.hpp"
#include <openssl/sha.h>
#include <openssl/rand.h>
#include <sstream>
#include <iomanip>
#include <cstring>

namespace gupt {
namespace security {

PasswordHash::Hash PasswordHash::hashPassword(const std::string& password, const std::string& salt) {
    Hash hash;
    std::string salted = salt + password;

    SHA256(reinterpret_cast<const unsigned char*>(salted.c_str()),
           salted.size(), hash.data());

    return hash;
}

bool PasswordHash::verifyPassword(const std::string& password, const Hash& hash,
                                 const std::string& salt) {
    auto computed_hash = hashPassword(password, salt);
    return std::memcmp(computed_hash.data(), hash.data(), hash.size()) == 0;
}

std::string PasswordHash::generateSalt(size_t length) {
    std::vector<unsigned char> salt(length);
    RAND_bytes(salt.data(), static_cast<int>(length));

    std::ostringstream oss;
    for (auto byte : salt) {
        oss << std::hex << std::setw(2) << std::setfill('0')
            << static_cast<int>(byte);
    }

    return oss.str();
}

std::string PasswordHash::hashToHex(const Hash& hash) {
    std::ostringstream oss;
    for (auto byte : hash) {
        oss << std::hex << std::setw(2) << std::setfill('0')
            << static_cast<int>(byte);
    }
    return oss.str();
}

PasswordHash::Hash PasswordHash::hexToHash(const std::string& hex) {
    Hash hash{};
    for (size_t i = 0; i < 32 && i * 2 < hex.size(); ++i) {
        std::string byte_str = hex.substr(i * 2, 2);
        hash[i] = static_cast<uint8_t>(std::stoi(byte_str, nullptr, 16));
    }
    return hash;
}

} // namespace security
} // namespace gupt
