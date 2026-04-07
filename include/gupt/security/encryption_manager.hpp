#pragma once

#include <vector>
#include <cstdint>
#include <string>

namespace gupt {
namespace security {

class EncryptionManager {
public:
    EncryptionManager();
    ~EncryptionManager();

    // Generate encryption key
    bool generateKey(size_t key_size = 32); // 256-bit

    // Set encryption key
    bool setKey(const std::vector<uint8_t>& key);

    // Encrypt data (AES-256-GCM)
    std::vector<uint8_t> encrypt(const uint8_t* data, size_t size);

    // Decrypt data
    std::vector<uint8_t> decrypt(const uint8_t* data, size_t size);

    // Get key
    const std::vector<uint8_t>& getKey() const { return key_; }

private:
    std::vector<uint8_t> key_;
    std::vector<uint8_t> iv_; // Initialization vector
};

} // namespace security
} // namespace gupt
