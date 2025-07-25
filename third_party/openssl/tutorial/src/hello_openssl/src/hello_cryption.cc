#include "hello_cryption.h"

#include <filesystem>
#include <fstream>
#include <iostream>

#include "cryption_util.h"

namespace {
constexpr const int kTestFileSizeLimit = 512 * 1024;
}

namespace {
std::string g_private_key_pem;
std::string g_public_key_pem;
std::string g_aes_key;
}  // namespace

bool TestGenerateKey() {
  auto rsa_key_tuple = cryption_util::GenerateRsaKey();
  auto [is_rsa_valid, private_key_pem, public_key_pem] = rsa_key_tuple;

  auto aes_key_tuple = cryption_util::GenerateAesKey();
  auto [is_aes_valid, aes_key] = aes_key_tuple;

  bool is_valid = is_rsa_valid && is_aes_valid;

  if (is_valid) {
    g_private_key_pem = private_key_pem;
    g_public_key_pem = public_key_pem;
    g_aes_key = aes_key;
  }

  return is_valid;
}

bool TestFileDecrypt(std::vector<uint8_t>& content, const std::string& full_file_path) {
  std::basic_string<char8_t> char8_full_file_path(full_file_path.begin(), full_file_path.end());

  std::filesystem::path path(char8_full_file_path);

  std::error_code err_code;
  if (!std::filesystem::exists(path, err_code)) {
    std::cerr << "File not exists: " << path;
    return false;
  }

  auto size = std::filesystem::file_size(path, err_code);
  if (size <= cryption_util::kRsaSignatureLen + cryption_util::kAesIvLen) {
    std::cerr << "File too small: " << path;
    return false;
  }

  if (size > kTestFileSizeLimit) {
    std::cerr << "File too large: " << path;
    return false;
  }

  std::vector<uint8_t> data(size);

  //
  try {
    std::ifstream file_stream;
    file_stream.open(path, std::ios::in | std::ios::binary);
    if (!file_stream.is_open()) {
      std::cerr << "Failed to open file: " << path;
      return false;
    }
    file_stream.read((char*)data.data(), size);
  } catch (const std::ifstream::failure& e) {
    std::cerr << "Failed to read file: " << path << ", error: " << e.what();
    return false;
  }

  content = cryption_util::FileDecrypt(data, g_aes_key, g_public_key_pem);
  if (content.empty()) {
    std::cerr << "Empty data after dec: " << path;
    return false;
  }

  return true;
}

std::string TestFileDecrypt(const std::string& file_path_str) {
  std::vector<uint8_t> content;

  if (!TestFileDecrypt(content, file_path_str)) {
    return "";
  }
  std::string ret;
  ret.assign(content.begin(), content.end());
  return ret;
}

bool TestFileEncrypt(const std::vector<uint8_t>& content, const std::string& full_file_path) {
  std::basic_string<char8_t> char8_full_file_path(full_file_path.begin(), full_file_path.end());

  std::filesystem::path path(char8_full_file_path);

  auto cipher = cryption_util::FileEncrypt(content, g_aes_key, g_private_key_pem);
  if (cipher.empty()) {
    std::cerr << "Encrypt failed: " << path;
    return false;
  }

  try {
    std::ofstream file_stream;
    file_stream.open(path, std::ios::out | std::ios::binary | std::ios::trunc);
    if (!file_stream.is_open()) {
      std::cerr << "Failed to open file: " << path;
      return false;
    }
    file_stream.write((char*)cipher.data(), cipher.size());
  } catch (const std::ofstream::failure& e) {
    std::cerr << "Failed to write file: " << path << ", error: " << e.what();
    return false;
  }
  return true;
}
void TestFileEncrypt(const std::string& content_str, const std::string& file_path_str) {
  std::vector<uint8_t> content;
  content.assign(content_str.begin(), content_str.end());
  if (!TestFileEncrypt(content, file_path_str)) {
    return;
  }
  return;
}
