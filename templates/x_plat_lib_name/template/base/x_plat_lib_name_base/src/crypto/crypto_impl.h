#pragma once

#include "x_plat_lib_name_base/crypto/crypto.h"

BEGIN_NAMESPACE_X_CRYPTO

bool RSAVerifySignatureWithPublicKey(const std::string& pkcs8_public_key, const std::vector<uint8_t>& signature,
                                     const uint8_t* data, size_t len);

std::vector<uint8_t> AESDecrypt(const uint8_t* cipher, size_t len, const std::string& key,
                                const std::vector<uint8_t>& iv);

END_NAMESPACE_X_CRYPTO
