#pragma once

#include <cstdint>
#include <sstream>
#include <string>

#include "zip7_wrapper/zip7_wrapper_export.h"

BEGIN_NAMESPACE_ZIP7_WRAPPER

class StringUtil {
 public:
  static std::wstring Utf8ToUtf16(const std::string& utf8_str);
  static std::string Utf16ToUtf8(const std::wstring& utf16_str);
};

END_NAMESPACE_ZIP7_WRAPPER
