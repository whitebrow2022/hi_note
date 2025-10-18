#include "openssl_util.h"

// stl
#include <filesystem>
#include <fstream>

// qt
#include <QDesktopServices>
#include <QFileInfo>
#include <QKeyEvent>
#include <QMessageBox>
#include <QMetaObject>
#include <QMetaProperty>
#include <QStandardPaths>
#include <QUrl>

// #undef OPENSSL_AVAILABLE
// #define OPENSSL_AVAILABLE 0

#if OPENSSL_AVAILABLE
#include "openssl/err.h"
#include "openssl/evp.h"
#include "openssl/pem.h"
#include "openssl/rsa.h"
#include "openssl/ssl.h"
#endif

// base
#include "x_plat_lib_name_base/log/logger.h"

namespace {
constexpr const int kRsaSignatureLength = 256;
constexpr const int kAesIvLength = 16;
constexpr const int kEncFileLenght = 512 * 1024;

constexpr const char kRsaPubKey[] =
    "-----BEGIN PUBLIC KEY-----\n"
    "MIIBIjANBgkqhkiG9w0BAQEFAAOCAQ8AMIIBCgKCAQEAnt8KIAFwHpBj6Th1maXg\n"
    "GQfkHLLjN4F2nDrWtDlFp5sZH91HYvOpQbVeqsDrZhfG6nlG6Tajkf69hF9PhcLF\n"
    "j6sTJc9HuK6qFKJYMGjQEC+zEfgjzWqaxgs3wSE7aNOLgifLpUVRy43vJiO7xQiL\n"
    "ZulUMy2tLwm9rA2TvZrJRyTj3c7gz4VRpRg6jLk8GLrTq5y9OJ7Ko2Jv+DQ8Wo3z\n"
    "GVxLewUJx8VecYkGOLJvwawlccjvnAj5jk3JIW8QF33d+HOKTEyyoOxXgCs6K0wo\n"
    "z5kCSdrmqqSQcwfbQIUrgrRjbuzSBANJ/Ce7PwiscAW7rl3MNuJU1MIx6VEjRXII\n"
    "swIDAQAB\n"
    "-----END PUBLIC KEY-----";
constexpr const char kAesEncKey[] = "1qck4mmSyJ+YQ10PKzdZ6+J6AuvUAR8TS/7AiIDNyTA=";
}  // namespace

namespace {
#if OPENSSL_AVAILABLE

// Function to decode Base64 in C++ using OpenSSL
std::string Base64Decode(const std::string& encoded_text) {
  BIO* bio = nullptr;
  BIO* b64 = nullptr;
  char* decode_buffer = nullptr;

  std::string decoded_string;

  do {
    decode_buffer = reinterpret_cast<char*>(malloc(encoded_text.size()));
    if (!decode_buffer) {
      break;
    }
    memset(decode_buffer, 0, encoded_text.size());

    // Create a base64 filter
    b64 = BIO_new(BIO_f_base64());
    if (!b64) {
      break;
    }
    bio = BIO_new_mem_buf(encoded_text.c_str(), -1);
    if (!bio) {
      break;
    }
    bio = BIO_push(b64, bio);
    if (!bio) {
      break;
    }

    // Disable newlines
    BIO_set_flags(bio, BIO_FLAGS_BASE64_NO_NL);

    // Decode
    int decoded_Length = BIO_read(bio, decode_buffer, static_cast<int>(encoded_text.size()));

    // Convert to a string
    decoded_string.append(decode_buffer, decoded_Length);
  } while (false);

  if (bio) {
    BIO_free_all(bio);
  }
  if (decode_buffer) {
    free(decode_buffer);
  }

  return decoded_string;
}

void HandleErrors() {
  ERR_print_errors_fp(stderr);
  abort();
}

EVP_PKEY* LoadRsaPubKeyFromString(const std::string& pub_key_str) {
  BIO* bio = BIO_new_mem_buf(pub_key_str.data(), static_cast<int>(pub_key_str.size()));
  if (!bio) {
    HandleErrors();
    return nullptr;
  }

  RSA* rsa = PEM_read_bio_RSA_PUBKEY(bio, NULL, NULL, NULL);
  BIO_free(bio);

  if (!rsa) {
    HandleErrors();
    return nullptr;
  }

  EVP_PKEY* pub_key = EVP_PKEY_new();
  if (!EVP_PKEY_assign_RSA(pub_key, rsa)) {
    HandleErrors();
    return nullptr;
  }

  return pub_key;
}

bool RSAVerifySignatureWithPublicKey(const std::string& pkcs8_public_key, const std::vector<uint8_t>& signature,
                                     const uint8_t* data, size_t len) {
  try {
    EVP_PKEY* pub_key = LoadRsaPubKeyFromString(pkcs8_public_key);
    EVP_MD_CTX* mdctx = nullptr;
    bool ret = false;
    do {
      if (!pub_key) {
        break;
      }
      mdctx = EVP_MD_CTX_new();
      if (!mdctx) {
        HandleErrors();
        break;
      }
      if (1 != EVP_DigestVerifyInit(mdctx, NULL, EVP_sha256(), NULL, pub_key)) {
        HandleErrors();
        break;
      }
      if (1 != EVP_DigestVerifyUpdate(mdctx, data, len)) {
        HandleErrors();
        break;
      }
      ret = EVP_DigestVerifyFinal(mdctx, signature.data(), signature.size()) == 1;
    } while (false);
    if (mdctx) {
      EVP_MD_CTX_free(mdctx);
    }
    if (pub_key) {
      EVP_PKEY_free(pub_key);
    }
    return ret;
  } catch (...) {
    return false;
  }
}

std::vector<uint8_t> AESDecrypt(const uint8_t* cipher, size_t cipher_len, const std::string& encode_key,
                                const std::vector<uint8_t>& iv) {
  std::vector<uint8_t> plaintext;
  EVP_CIPHER_CTX* ctx = EVP_CIPHER_CTX_new();
  do {
    if (!ctx) {
      HandleErrors();
      break;
    }
    int len;
    int plaintext_len;
    plaintext.resize(cipher_len + EVP_MAX_BLOCK_LENGTH);

    auto key = Base64Decode(encode_key);
    if (1 != EVP_DecryptInit_ex(ctx, EVP_aes_256_cbc(), NULL, reinterpret_cast<const unsigned char*>(key.c_str()),
                                iv.data())) {
      HandleErrors();
      break;
    }
    if (1 != EVP_DecryptUpdate(ctx, plaintext.data(), &len, cipher, static_cast<int>(cipher_len))) {
      HandleErrors();
      break;
    }
    plaintext_len = len;
    if (1 != EVP_DecryptFinal_ex(ctx, plaintext.data() + len, &len)) {
      HandleErrors();
      break;
    }
    plaintext_len += len;
    plaintext.resize(plaintext_len);
  } while (false);
  if (ctx) {
    EVP_CIPHER_CTX_free(ctx);
  }
  return plaintext;
}

std::vector<uint8_t> FileDecrypt(const uint8_t* data, size_t len, const std::string& aes_key,
                                 const std::string& pcks8_public_key) {
  if (len <= kRsaSignatureLength + kAesIvLength) {
    return {};
  }

  // movable pointer
  const uint8_t* p = data;

  // read RSA signature (256 bytes)
  std::vector<uint8_t> signature(p, p + kRsaSignatureLength);
  p += kRsaSignatureLength;

  // verify RSA signature with public key
  if (!RSAVerifySignatureWithPublicKey(pcks8_public_key, signature, p, len - kRsaSignatureLength)) {
    return {};
  }

  // read AES iv (16 bytes)
  std::vector<uint8_t> iv(p, p + kAesIvLength);
  p += kAesIvLength;
  std::string iv_str(p, p + kAesIvLength);
  LOG_INFO() << "iv: " << iv_str;
  return AESDecrypt(p, len - kRsaSignatureLength - kAesIvLength, aes_key, iv);
}

std::vector<uint8_t> AesEncrypt(const uint8_t* plaintext, size_t plaintext_len, const std::vector<uint8_t>& aes_key,
                                const std::vector<uint8_t>& iv) {
  std::vector<uint8_t> cipher_ret;
  EVP_CIPHER_CTX* ctx = nullptr;
  do {
    ctx = EVP_CIPHER_CTX_new();
    if (!ctx) {
      HandleErrors();
      break;
    }
    if (EVP_EncryptInit_ex(ctx, EVP_aes_256_cbc(), NULL, aes_key.data(), iv.data()) != 1) {
      HandleErrors();
      break;
    }
    std::vector<uint8_t> ciphertext(static_cast<int>(plaintext_len) + EVP_CIPHER_block_size(EVP_aes_256_cbc()));
    int len;
    int ciphertext_len;
    if (EVP_EncryptUpdate(ctx, ciphertext.data(), &len, reinterpret_cast<const uint8_t*>(plaintext),
                          static_cast<int>(plaintext_len)) != 1) {
      HandleErrors();
      break;
    }
    ciphertext_len = len;

    if (EVP_EncryptFinal_ex(ctx, ciphertext.data() + len, &len) != 1) {
      HandleErrors();
      break;
    }
    ciphertext_len += len;

    // Resize the ciphertext to the actual size
    ciphertext.resize(ciphertext_len);
    cipher_ret = std::move(ciphertext);
  } while (false);

  if (ctx) {
    EVP_CIPHER_CTX_free(ctx);
  }

  return cipher_ret;
}

std::vector<uint8_t> FileEncrypt(const uint8_t* plaintext, size_t plaintext_len, const std::vector<uint8_t>& aes_key,
                                 const std::string& /*pcks8_public_key*/) {
  // 128 bit IV
  std::vector<uint8_t> iv(kAesIvLength, (uint8_t)(0));
  // You should generate a proper random IV for actual usage.
  for (size_t i = 0; i < kAesIvLength; ++i) {
    iv[i] = static_cast<uint8_t>(i);
  }
  auto ciphertext = AesEncrypt(plaintext, plaintext_len, aes_key, iv);
  std::vector<uint8_t> clipher_file_content = iv;
  clipher_file_content.insert(clipher_file_content.end(), ciphertext.begin(), ciphertext.end());
}
#endif
}  // namespace

void OpensslUtil::InitOpenssl() {}
void OpensslUtil::TestOpenssl() {
#if OPENSSL_AVAILABLE
  QString qJsonString;
  bool isDecryptSuccess = false;
  std::string dat_file_path = "app.dat";
  do {
    // clang-format off
#if defined(Q_OS_WIN)
      dat_file_path = std::string(R"") + dat_file_path;
#else
  QString homeDir = QStandardPaths::writableLocation(QStandardPaths::HomeLocation);
      dat_file_path = homeDir.toStdString() + "/Downloads/" + dat_file_path;
#endif
    // clang-format on

    std::filesystem::path file_path = std::filesystem::u8path(dat_file_path);
    std::error_code err_code;
    if (!std::filesystem::exists(file_path, err_code)) {
      LOG_ERROR() << "File too small:" << file_path.u8string();
      break;
    }
    // check size
    auto size = std::filesystem::file_size(file_path);
    if (size <= kRsaSignatureLength + kAesIvLength) {
      LOG_ERROR() << "File too small:" << file_path.u8string();
      break;
    }

    // check size
    if (size > kEncFileLenght) {
      LOG_INFO() << "File too large:" << file_path.u8string();
      break;
    }

    // prepare buffer
    std::vector<uint8_t> rawdata(size);

    std::ifstream file_stream;
    file_stream.open(file_path, std::ios::in | std::ios::binary);
    if (!file_stream.is_open()) {
      LOG_ERROR() << "Failed to open file:" << file_path.u8string();
      break;
    }
    file_stream.read(reinterpret_cast<char*>(rawdata.data()), size);

    auto readable_data = FileDecrypt(rawdata.data(), size, kAesEncKey, kRsaPubKey);

    std::string ret_str(reinterpret_cast<const char*>(readable_data.data()), readable_data.size());

    qJsonString = QString::fromStdString(ret_str);
    LOG_INFO() << " app data: " << ret_str;
    isDecryptSuccess = true;
  } while (false);

  if (!isDecryptSuccess) {
    LOG_ERROR() << "Failed to read file:" << dat_file_path;
  }
  // qJsonString;
#endif
}
void OpensslUtil::UnInitOpenssl() {}
