#pragma once

#include <cstdint>
#include <sstream>
#include <string>

#include "x_plat_lib_name_base/x_plat_lib_name_base_export.h"

BEGIN_NAMESPACE_X_PLAT_LIB_NAME_BASE

class X_PLAT_LIB_NAME_BASE_API StringUtil {
 public:
  static std::wstring Utf8ToUtf16(const std::string& utf8_str);
  static std::string Utf16ToUtf8(const std::wstring& utf16_str);
};

END_NAMESPACE_X_PLAT_LIB_NAME_BASE
