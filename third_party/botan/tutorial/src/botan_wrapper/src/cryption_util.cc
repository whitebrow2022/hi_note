#include "cryption_util.h"

//
#include <iomanip>
#include <sstream>

//
#include <botan/auto_rng.h>
#include <botan/base64.h>
#include <botan/cipher_mode.h>
#include <botan/hash.h>
#include <botan/hex.h>
#include <botan/pem.h>
#include <botan/pkcs8.h>
#include <botan/pubkey.h>
#include <botan/rsa.h>
#include <botan/x509_key.h>

namespace cryption_util {

bool RsaVerifySignatureWithPublicKey(const std::string& pkcs8_public_key, const std::vector<uint8_t>& signature,
                                     const uint8_t* data, size_t data_len) {
  try {
    Botan::AutoSeeded_RNG rng;
    Botan::DataSource_Memory key_data(pkcs8_public_key);
    auto pub_key = Botan::X509::load_key(key_data);
    if (!pub_key) {
      return false;
    }

    Botan::PK_Verifier rsa_verifier(*pub_key, "PKCS1v15(SHA-256)");
    return rsa_verifier.verify_message(data, data_len, signature.data(), signature.size());
  } catch (...) {
    return false;
  }
}
bool RsaSignatureWithPrivateKey(std::vector<uint8_t>& signature, const uint8_t* data, size_t data_len,
                                const std::string& pkcs8_private_key) {
  try {
    Botan::AutoSeeded_RNG rng;
    Botan::DataSource_Memory key_data(pkcs8_private_key);
    auto private_key = Botan::PKCS8::load_key(key_data);
    if (!private_key) {
      return false;
    }

    Botan::PK_Signer rsa_signer(*private_key, rng, "PKCS1v15(SHA-256)");
    signature = rsa_signer.sign_message(data, data_len, rng);
    return true;
  } catch (...) {
    return false;
  }
}

std::vector<uint8_t> AesDecrypt(const uint8_t* cipher, size_t cipher_len, const std::string& aes_key,
                                const std::vector<uint8_t>& iv) {
  auto key_data = Botan::base64_decode(aes_key);
  Botan::SymmetricKey k(key_data);
  Botan::InitializationVector i(iv);

  std::vector<uint8_t> plain(cipher, cipher + cipher_len);
  auto decryptor = Botan::Cipher_Mode::create("AES-256/CBC", Botan::Cipher_Dir::Decryption);
  decryptor->set_key(k);
  decryptor->start(i);
  decryptor->finish(plain);
  return plain;
}
std::vector<uint8_t> AesDecrypt(const std::vector<uint8_t>& cipher, const std::string& aes_key,
                                const std::vector<uint8_t>& iv) {
  return AesDecrypt(cipher.data(), cipher.size(), aes_key, iv);
}

std::vector<uint8_t> AesEncrypt(const uint8_t* plain, size_t plain_len, const std::string& aes_key,
                                std::vector<uint8_t>& iv) {
  auto key_data = Botan::base64_decode(aes_key);
  Botan::SymmetricKey k(key_data);
  Botan::AutoSeeded_RNG rng;
  Botan::InitializationVector i(rng, kAesIvLen);
  iv.assign(i.begin(), i.end());

  std::vector<uint8_t> cipher(plain, plain + plain_len);
  auto encryptor = Botan::Cipher_Mode::create("AES-256/CBC", Botan::Cipher_Dir::Encryption);
  encryptor->set_key(k);
  encryptor->start(i);
  encryptor->finish(cipher);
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
    Botan::AutoSeeded_RNG rng;
    Botan::RSA_PrivateKey private_key(rng, key_size);
    auto public_key = Botan::RSA_PublicKey(private_key);
    private_key_pem = Botan::PKCS8::PEM_encode(private_key);
    if (private_key_pem.empty()) {
      break;
    }
    public_key_pem = Botan::X509::PEM_encode(public_key);
    is_valid = true;
  } while (false);

  std::tuple<bool, std::string, std::string> ret = {is_valid, private_key_pem, public_key_pem};
  return ret;
}

std::tuple<bool, std::string> GenerateAesKey(size_t key_size) {
  bool is_valid = false;
  std::string aes_key;
  do {
    Botan::AutoSeeded_RNG rng;
    Botan::InitializationVector aes_raw_key(rng, key_size);
    aes_key = Botan::base64_encode(aes_raw_key);
    is_valid = true;
  } while (false);
  std::tuple<bool, std::string> ret = {is_valid, aes_key};
  return ret;
}

}  // namespace cryption_util
