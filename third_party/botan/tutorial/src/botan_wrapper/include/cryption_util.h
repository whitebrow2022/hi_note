#pragma once

#include <cstdint>
#include <string>
#include <tuple>
#include <vector>

namespace cryption_util {

constexpr const int kRsaSignatureLen = 256;
constexpr const int kAesIvLen = 16;

bool RsaVerifySignatureWithPublicKey(const std::string& pkcs8_public_key, const std::vector<uint8_t>& signature,
                                     const uint8_t* data, size_t data_len);
bool RsaSignatureWithPrivateKey(std::vector<uint8_t>& signature, const uint8_t* data, size_t data_len,
                                const std::string& pkcs8_private_key);

std::vector<uint8_t> AesDecrypt(const uint8_t* cipher, size_t cipher_len, const std::string& aes_key,
                                const std::vector<uint8_t>& iv);
std::vector<uint8_t> AesDecrypt(const std::vector<uint8_t>& cipher, const std::string& aes_key,
                                const std::vector<uint8_t>& iv);

std::vector<uint8_t> AesEncrypt(const uint8_t* plain, size_t plain_len, const std::string& aes_key,
                                std::vector<uint8_t>& iv);
std::vector<uint8_t> AesEncrypt(const std::vector<uint8_t>& plain, const std::string& aes_key,
                                std::vector<uint8_t>& iv);

std::vector<uint8_t> FileDecrypt(const uint8_t* data, size_t data_len, const std::string& aes_key,
                                 std::string& pcks8_public_key);
std::vector<uint8_t> FileDecrypt(const std::vector<uint8_t>& data, const std::string& aes_key,
                                 std::string& pcks8_public_key);

std::vector<uint8_t> FileEncrypt(const uint8_t* plain, size_t plain_len, const std::string& aes_key,
                                 std::string& pkcs8_private_key);
std::vector<uint8_t> FileEncrypt(const std::vector<uint8_t>& plain, const std::string& aes_key,
                                 std::string& pkcs8_private_key);

std::tuple<bool, std::string, std::string> GenerateRsaKey(size_t key_size = 2048);
std::tuple<bool, std::string> GenerateAesKey(size_t key_size = 32);
}  // namespace cryption_util
