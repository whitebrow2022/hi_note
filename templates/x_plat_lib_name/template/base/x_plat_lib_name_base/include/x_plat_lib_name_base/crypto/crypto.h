#pragma once

#include "x_plat_lib_name_base/x_plat_lib_name_base_export.h"

// stl headers
#include <string>
#include <unordered_map>
#include <vector>

#define BEGIN_NAMESPACE_X_CRYPTO BEGIN_NAMESPACE_X_PLAT_LIB_NAME_BASE namespace x_crypto {
#define END_NAMESPACE_X_CRYPTO \
  }                            \
  END_NAMESPACE_X_PLAT_LIB_NAME_BASE
#define X_CRYPTO X_PLAT_LIB_NAME_BASE::x_crypto

BEGIN_NAMESPACE_X_CRYPTO

std::vector<uint8_t> X_PLAT_LIB_NAME_BASE_API XFileDecrypt(const uint8_t* data, size_t len, const std::string& aes_key,
                                                           const std::string& pcks8_public_key);

END_NAMESPACE_X_CRYPTO
