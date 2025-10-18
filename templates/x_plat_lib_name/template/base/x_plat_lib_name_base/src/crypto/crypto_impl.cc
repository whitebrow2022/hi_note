#include "crypto_impl.h"

#include <iomanip>
#include <sstream>

#include "botan/auto_rng.h"
#include "botan/base64.h"
#include "botan/cipher_mode.h"
#include "botan/hash.h"
#include "botan/hex.h"
#include "botan/pkcs8.h"
#include "botan/pubkey.h"
#include "botan/rsa.h"
#include "botan/x509_key.h"

BEGIN_NAMESPACE_X_CRYPTO

bool RSAVerifySignatureWithPublicKey(const std::string& pkcs8_public_key, const std::vector<uint8_t>& signature,
                                     const uint8_t* data, size_t len) {
  try {
    Botan::AutoSeeded_RNG rng;
    Botan::DataSource_Memory keyData(pkcs8_public_key);
    auto pubKey = Botan::X509::load_key(keyData);
    if (!pubKey) {
      // key load fail
      return {};
    }

    Botan::PK_Verifier rsaVerifier(*pubKey, "PKCS1v15(SHA-256)");
    return rsaVerifier.verify_message(data, len, signature.data(), signature.size());
  } catch (...) {
    return false;
  }
}

std::vector<uint8_t> AESDecrypt(const uint8_t* cipher, size_t len, const std::string& key,
                                const std::vector<uint8_t>& iv) {
  // Decode the base64 encoded key string to a byte array
  auto keyData = Botan::base64_decode(key);
  Botan::SymmetricKey k(keyData);
  Botan::InitializationVector i(iv);

  // Create a decryptor with the key, the IV, and the cipher mode
  std::vector<uint8_t> plain(cipher, cipher + len);
  std::unique_ptr<Botan::Cipher_Mode> decryptor(
      Botan::Cipher_Mode::create("AES-256/CBC", Botan::Cipher_Dir::Decryption));
  decryptor->set_key(k);
  decryptor->start(i);
  decryptor->finish(plain);
  return plain;
}

END_NAMESPACE_X_CRYPTO
