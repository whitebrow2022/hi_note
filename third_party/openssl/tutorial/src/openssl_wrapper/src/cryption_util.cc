#include "cryption_util.h"

#include <openssl/bn.h>
#include <openssl/err.h>
#include <openssl/evp.h>
#include <openssl/pem.h>
#include <openssl/rand.h>
#include <openssl/rsa.h>

#include <iostream>

namespace {
bool Base64Decode(const std::string& base64Input, std::vector<uint8_t>& decodedOutput) {
  // Step 1: Create a memory BIO for Base64 decoding
  BIO* bio = BIO_new_mem_buf(base64Input.c_str(), (int)base64Input.length());
  if (!bio) {
    std::cerr << "Failed to create BIO for Base64 input.\n";
    return false;
  }

  // Configure the BIO to perform Base64 decoding
  BIO* b64 = BIO_new(BIO_f_base64());
  bio = BIO_push(b64, bio);

  // Disable automatic line break processing during decoding
  BIO_set_flags(bio, BIO_FLAGS_BASE64_NO_NL);

  // Allocate a buffer for the output
  size_t maxOutputLen = base64Input.length();
  decodedOutput.resize(maxOutputLen);

  // Step 2: Read and decode Base64-encoded data from the BIO
  int decodedSize = BIO_read(bio, decodedOutput.data(), static_cast<int>(maxOutputLen));
  if (decodedSize <= 0) {
    std::cerr << "Error during Base64 decoding.\n";
    BIO_free_all(bio);
    return false;
  }

  // Resize the output vector to match the actual size of the decoded data
  decodedOutput.resize(decodedSize);

  // Step 3: Clean up the BIO stack
  BIO_free_all(bio);

  return true;
}

std::string Base64Encode(const std::vector<uint8_t>& input) {
  BIO *bio, *b64;
  BUF_MEM* bufferPtr;

  b64 = BIO_new(BIO_f_base64());
  bio = BIO_new(BIO_s_mem());
  bio = BIO_push(b64, bio);

  BIO_set_flags(bio, BIO_FLAGS_BASE64_NO_NL);

  BIO_write(bio, input.data(), (int)input.size());
  BIO_flush(bio);

  BIO_get_mem_ptr(bio, &bufferPtr);
  std::string encodedData(bufferPtr->data, bufferPtr->length);

  BIO_free_all(bio);

  return encodedData;
}

std::string EvpPkeyToString(EVP_PKEY* pkey, bool is_private) {
  if (!pkey) {
    return "";
  }

  std::string result;
  BIO* mem_bio = BIO_new(BIO_s_mem());  // =
  if (!mem_bio) {
    return "";
  }

  if (is_private) {
    if (PEM_write_bio_PKCS8PrivateKey(mem_bio, pkey, nullptr, nullptr, 0, nullptr, nullptr) != 1) {
      return "";
    }
  } else {
    if (PEM_write_bio_PUBKEY(mem_bio, pkey) != 1) {
      return "";
    }
  }

  char* data;
  long len = BIO_get_mem_data(mem_bio, &data);
  if (len <= 0) {
    return "";
  }
  result.assign(data, len);

  BIO_free(mem_bio);
  return result;
}
}  // namespace

namespace cryption_util {

bool RsaVerifySignatureWithPublicKey(const std::string& pkcs8_public_key, const std::vector<uint8_t>& signature,
                                     const uint8_t* data, size_t data_len) {
  BIO* bio = BIO_new_mem_buf(pkcs8_public_key.c_str(), (int)pkcs8_public_key.size());
  if (!bio) {
    std::cerr << "Failed to create BIO for public key.\n";
    return false;
  }

  EVP_PKEY* pkey = PEM_read_bio_PUBKEY(bio, nullptr, nullptr, nullptr);
  BIO_free(bio);

  if (!pkey) {
    std::cerr << "Failed to load PKCS#8 public key from string.\n";
    return false;
  }

  EVP_MD_CTX* ctx = EVP_MD_CTX_new();
  if (!ctx) {
    std::cerr << "Failed to create EVP_MD_CTX.\n";
    return false;
  }

  if (EVP_DigestVerifyInit(ctx, nullptr, EVP_sha256(), nullptr, pkey) != 1) {
    std::cerr << "Failed to initialize verification.\n";
    EVP_MD_CTX_free(ctx);
    return false;
  }

  if (EVP_DigestVerifyUpdate(ctx, data, data_len) != 1) {
    std::cerr << "Failed to update verification.\n";
    EVP_MD_CTX_free(ctx);
    return false;
  }

  int result = EVP_DigestVerifyFinal(ctx, signature.data(), signature.size());
  EVP_MD_CTX_free(ctx);

  if (result == 1) {
    std::cout << "Signature verification successful.\n";
    return true;
  } else if (result == 0) {
    std::cerr << "Signature verification failed.\n";
    return false;
  } else {
    std::cerr << "Error during signature verification.\n";
    return false;
  }
}
bool RsaSignatureWithPrivateKey(std::vector<uint8_t>& signature, const uint8_t* data, size_t data_len,
                                const std::string& pkcs8_private_key) {
  BIO* bio = BIO_new_mem_buf(pkcs8_private_key.c_str(), (int)pkcs8_private_key.size());
  if (!bio) {
    std::cerr << "Failed to create BIO for private key.\n";
    return false;
  }

  EVP_PKEY* pkey = PEM_read_bio_PrivateKey(bio, nullptr, nullptr, nullptr);
  BIO_free(bio);

  if (!pkey) {
    std::cerr << "Failed to load PKCS#8 private key from string.\n";
    return false;
  }

  EVP_MD_CTX* ctx = EVP_MD_CTX_new();
  if (!ctx) {
    std::cerr << "Failed to create EVP_MD_CTX.\n";
    return false;
  }

  if (EVP_DigestSignInit(ctx, nullptr, EVP_sha256(), nullptr, pkey) != 1) {
    std::cerr << "Failed to initialize signature generation.\n";
    EVP_MD_CTX_free(ctx);
    return false;
  }

  if (EVP_DigestSignUpdate(ctx, data, data_len) != 1) {
    std::cerr << "Failed to update signature generation.\n";
    EVP_MD_CTX_free(ctx);
    return false;
  }

  size_t sigLen;
  if (EVP_DigestSignFinal(ctx, nullptr, &sigLen) != 1) {
    std::cerr << "Failed to finalize signature size determination.\n";
    EVP_MD_CTX_free(ctx);
    return false;
  }

  signature.resize(sigLen);
  if (EVP_DigestSignFinal(ctx, signature.data(), &sigLen) != 1) {
    std::cerr << "Failed to finalize the signature.\n";
    EVP_MD_CTX_free(ctx);
    return false;
  }
  signature.resize(sigLen);

  EVP_MD_CTX_free(ctx);
  return true;
}

std::vector<uint8_t> AesDecrypt(const uint8_t* cipher, size_t cipher_len, const std::string& aes_key,
                                const std::vector<uint8_t>& iv) {
  EVP_CIPHER_CTX* ctx = EVP_CIPHER_CTX_new();
  if (!ctx) {
    std::cerr << "Failed to create EVP_CIPHER_CTX.\n";
    return {};
  }

  std::vector<uint8_t> key_data;
  if (!Base64Decode(aes_key, key_data)) {
    return {};
  }
  if (EVP_DecryptInit_ex(ctx, EVP_aes_256_cbc(), nullptr, key_data.data(), iv.data()) != 1) {
    std::cerr << "Failed to initialize AES decryption.\n";
    EVP_CIPHER_CTX_free(ctx);
    return {};
  }

  std::vector<uint8_t> plain(cipher_len);
  int len = 0, plaintextLen = 0;
  if (EVP_DecryptUpdate(ctx, plain.data(), &len, cipher, (int)cipher_len) != 1) {
    std::cerr << "Failed to decrypt data.\n";
    EVP_CIPHER_CTX_free(ctx);
    return {};
  }
  plaintextLen = len;

  if (EVP_DecryptFinal_ex(ctx, (unsigned char*)(cipher + len), &len) != 1) {
    std::cerr << "Decryption failed during finalization.\n";
    EVP_CIPHER_CTX_free(ctx);
    return {};
  }
  plaintextLen += len;

  plain.resize(plaintextLen);

  EVP_CIPHER_CTX_free(ctx);

  return plain;
}
std::vector<uint8_t> AesDecrypt(const std::vector<uint8_t>& cipher, const std::string& aes_key,
                                const std::vector<uint8_t>& iv) {
  return AesDecrypt(cipher.data(), cipher.size(), aes_key, iv);
}

std::vector<uint8_t> AesEncrypt(const uint8_t* plain, size_t plain_len, const std::string& aes_key,
                                std::vector<uint8_t>& iv) {
  iv.resize(kAesIvLen);
  RAND_bytes(iv.data(), (int)iv.size());
  EVP_CIPHER_CTX* ctx = EVP_CIPHER_CTX_new();
  if (!ctx) {
    return {};
  }
  std::vector<uint8_t> key_data;
  if (!Base64Decode(aes_key, key_data)) {
    return {};
  }
  if (EVP_EncryptInit_ex(ctx, EVP_aes_256_cbc(), NULL, key_data.data(), iv.data()) != 1) {
    return {};
  }
  std::vector<uint8_t> cipher(plain_len + kAesIvLen);
  int len = 0;
  int ciphertext_len = 0;
  if (EVP_EncryptUpdate(ctx, cipher.data(), &len, reinterpret_cast<const unsigned char*>(plain), (int)plain_len) != 1) {
    return {};
  }
  ciphertext_len = len;
  if (EVP_EncryptFinal_ex(ctx, cipher.data() + len, &len) != 1) {
    return {};
  }
  ciphertext_len += len;
  EVP_CIPHER_CTX_free(ctx);
  cipher.resize(ciphertext_len);
  return cipher;
}

std::vector<uint8_t> AesEncrypt(const std::vector<uint8_t>& plain, const std::string& aes_key,
                                std::vector<uint8_t>& iv) {
  return AesEncrypt(plain.data(), plain.size(), aes_key, iv);
}

std::vector<uint8_t> FileDecrypt(const uint8_t* data, size_t data_len, const std::string& aes_key,
                                 std::string& pcks8_public_key) {
  if (data_len <= kRsaSignatureLen + kAesIvLen) {
    return {};
  }

  const uint8_t* p = data;

  std::vector<uint8_t> signature(p, p + kRsaSignatureLen);
  p += kRsaSignatureLen;

  if (!RsaVerifySignatureWithPublicKey(pcks8_public_key, signature, p, data_len - kRsaSignatureLen)) {
    return {};
  }

  std::vector<uint8_t> iv(p, p + kAesIvLen);
  p += kAesIvLen;

  return AesDecrypt(p, data_len - kRsaSignatureLen - kAesIvLen, aes_key, iv);
}
std::vector<uint8_t> FileDecrypt(const std::vector<uint8_t>& data, const std::string& aes_key,
                                 std::string& pcks8_public_key) {
  return FileDecrypt(data.data(), data.size(), aes_key, pcks8_public_key);
}

std::vector<uint8_t> FileEncrypt(const uint8_t* plain, size_t plain_len, const std::string& aes_key,
                                 std::string& pkcs8_private_key) {
  std::vector<uint8_t> iv;
  auto cipher = AesEncrypt(plain, plain_len, aes_key, iv);
  if (cipher.empty() || iv.size() != kAesIvLen) {
    return {};
  }
  cipher.insert(cipher.begin(), iv.begin(), iv.end());

  std::vector<uint8_t> signature;
  if (!RsaSignatureWithPrivateKey(signature, cipher.data(), cipher.size(), pkcs8_private_key)) {
    return {};
  }
  if (signature.size() != kRsaSignatureLen) {
    return {};
  }
  cipher.insert(cipher.begin(), signature.begin(), signature.end());
  return cipher;
}
std::vector<uint8_t> FileEncrypt(const std::vector<uint8_t>& plain, const std::string& aes_key,
                                 std::string& pkcs8_private_key) {
  return FileEncrypt(plain.data(), plain.size(), aes_key, pkcs8_private_key);
}

std::tuple<bool, std::string, std::string> GenerateRsaKey(size_t key_size) {
  bool is_valid = false;
  std::string private_key_pem;
  std::string public_key_pem;
  do {
    RSA* rsa = RSA_new();
    if (!rsa) {
      break;
    }
    BIGNUM* big_number = BN_new();
    if (!big_number) {
      break;
    }
    if (BN_set_word(big_number, RSA_F4) != 1) {
      break;
    }
    if (RSA_generate_key_ex(rsa, (int)key_size, big_number, nullptr) != 1) {
      break;
    }

    EVP_PKEY* pkey = EVP_PKEY_new();
    if (!pkey || EVP_PKEY_assign_RSA(pkey, rsa) != 1) {
      break;
    }

    public_key_pem = EvpPkeyToString(pkey, false);
    private_key_pem = EvpPkeyToString(pkey, true);

    if (!private_key_pem.empty() && !public_key_pem.empty()) {
      is_valid = true;
    }
  } while (false);

  std::tuple<bool, std::string, std::string> ret = {is_valid, private_key_pem, public_key_pem};
  return ret;
}
std::tuple<bool, std::string> GenerateAesKey(size_t key_size) {
  bool is_valid = false;
  std::string aes_key;
  do {
    std::vector<uint8_t> buffer(key_size);
    if (RAND_bytes(buffer.data(), (int)key_size) != 1) {
      break;
    }
    aes_key = Base64Encode(buffer);
    if (aes_key.empty()) {
      break;
    }
    is_valid = true;
  } while (false);
  std::tuple<bool, std::string> ret = {is_valid, aes_key};
  return ret;
}

}  // namespace cryption_util
