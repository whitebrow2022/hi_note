#include "x_plat_lib_name_base/crypto/crypto.h"

#include <mutex>

#include "crypto_impl.h"
#include "x_plat_lib_name_base/log/logger.h"

BEGIN_NAMESPACE_X_CRYPTO

namespace {
constexpr const int kRsaSignatureLength = 256;
constexpr const int kAesIvLength = 16;
}  // namespace

std::vector<uint8_t> X_PLAT_LIB_NAME_BASE_API XFileDecrypt(const uint8_t* data, size_t len, const std::string& aes_key,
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
  return AESDecrypt(p, len - kRsaSignatureLength - kAesIvLength, aes_key, iv);
}

END_NAMESPACE_X_CRYPTO
