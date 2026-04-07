#include "gupt/security/encryption_manager.hpp"
#include "gupt/common/logger.hpp"
#include <openssl/evp.h>
#include <openssl/rand.h>
#include <cstring>

namespace gupt {
namespace security {

EncryptionManager::EncryptionManager() {
    iv_.resize(16); // 128-bit IV for AES
}

EncryptionManager::~EncryptionManager() {
    // Clear sensitive data
    if (!key_.empty()) {
        OPENSSL_cleanse(key_.data(), key_.size());
    }
    if (!iv_.empty()) {
        OPENSSL_cleanse(iv_.data(), iv_.size());
    }
}

bool EncryptionManager::generateKey(size_t key_size) {
    key_.resize(key_size);
    if (RAND_bytes(key_.data(), static_cast<int>(key_size)) != 1) {
        LOG_ERROR("Failed to generate encryption key");
        return false;
    }

    if (RAND_bytes(iv_.data(), static_cast<int>(iv_.size())) != 1) {
        LOG_ERROR("Failed to generate IV");
        return false;
    }

    LOG_INFO("Encryption key generated");
    return true;
}

bool EncryptionManager::setKey(const std::vector<uint8_t>& key) {
    if (key.size() < 16) {
        LOG_ERROR("Key size too small");
        return false;
    }

    key_ = key;
    LOG_INFO("Encryption key set");
    return true;
}

std::vector<uint8_t> EncryptionManager::encrypt(const uint8_t* data, size_t size) {
    if (key_.empty()) {
        LOG_ERROR("Encryption key not set");
        return {};
    }

    EVP_CIPHER_CTX* ctx = EVP_CIPHER_CTX_new();
    if (!ctx) {
        LOG_ERROR("Failed to create cipher context");
        return {};
    }

    // Initialize encryption
    if (EVP_EncryptInit_ex(ctx, EVP_aes_256_cbc(), nullptr, key_.data(), iv_.data()) != 1) {
        LOG_ERROR("Failed to initialize encryption");
        EVP_CIPHER_CTX_free(ctx);
        return {};
    }

    // Allocate output buffer
    std::vector<uint8_t> encrypted(size + EVP_CIPHER_block_size(EVP_aes_256_cbc()));
    int out_len = 0;

    // Encrypt
    if (EVP_EncryptUpdate(ctx, encrypted.data(), &out_len, data, static_cast<int>(size)) != 1) {
        LOG_ERROR("Encryption failed");
        EVP_CIPHER_CTX_free(ctx);
        return {};
    }

    int final_len = 0;
    if (EVP_EncryptFinal_ex(ctx, encrypted.data() + out_len, &final_len) != 1) {
        LOG_ERROR("Encryption finalization failed");
        EVP_CIPHER_CTX_free(ctx);
        return {};
    }

    encrypted.resize(out_len + final_len);
    EVP_CIPHER_CTX_free(ctx);

    return encrypted;
}

std::vector<uint8_t> EncryptionManager::decrypt(const uint8_t* data, size_t size) {
    if (key_.empty()) {
        LOG_ERROR("Decryption key not set");
        return {};
    }

    EVP_CIPHER_CTX* ctx = EVP_CIPHER_CTX_new();
    if (!ctx) {
        LOG_ERROR("Failed to create cipher context");
        return {};
    }

    // Initialize decryption
    if (EVP_DecryptInit_ex(ctx, EVP_aes_256_cbc(), nullptr, key_.data(), iv_.data()) != 1) {
        LOG_ERROR("Failed to initialize decryption");
        EVP_CIPHER_CTX_free(ctx);
        return {};
    }

    // Allocate output buffer
    std::vector<uint8_t> decrypted(size + EVP_CIPHER_block_size(EVP_aes_256_cbc()));
    int out_len = 0;

    // Decrypt
    if (EVP_DecryptUpdate(ctx, decrypted.data(), &out_len, data, static_cast<int>(size)) != 1) {
        LOG_ERROR("Decryption failed");
        EVP_CIPHER_CTX_free(ctx);
        return {};
    }

    int final_len = 0;
    if (EVP_DecryptFinal_ex(ctx, decrypted.data() + out_len, &final_len) != 1) {
        LOG_ERROR("Decryption finalization failed");
        EVP_CIPHER_CTX_free(ctx);
        return {};
    }

    decrypted.resize(out_len + final_len);
    EVP_CIPHER_CTX_free(ctx);

    return decrypted;
}

} // namespace security
} // namespace gupt
