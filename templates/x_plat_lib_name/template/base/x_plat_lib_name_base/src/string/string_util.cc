#include "x_plat_lib_name_base/string/string_util.h"

// os headers
#if defined(WIN32)
#include <Windows.h>
#endif

// stl headers
#include <codecvt>
#include <string>
#include <vector>

BEGIN_NAMESPACE_X_PLAT_LIB_NAME_BASE

std::wstring StringUtil::Utf8ToUtf16(const std::string& utf8_str) {
#if defined(WIN32)
  int utf16_str_len =
      ::MultiByteToWideChar(CP_UTF8, 0, utf8_str.c_str(), static_cast<int>(utf8_str.length()), nullptr, 0);
  std::vector<wchar_t> utf16_buff(utf16_str_len + 1, 0);
  ::MultiByteToWideChar(CP_UTF8, 0, utf8_str.c_str(), static_cast<int>(utf8_str.length()), utf16_buff.data(),
                        static_cast<DWORD>(utf16_buff.size() - 1));
  std::wstring utf16_str(utf16_buff.data());
  return utf16_str;
#else
  using convert_t = std::codecvt_utf8<wchar_t>;
  std::wstring_convert<convert_t> converter;
  return converter.from_bytes(utf8_str);
#endif
}
std::string StringUtil::Utf16ToUtf8(const std::wstring& utf16_str) {
#if defined(WIN32)
  int utf8_str_len = ::WideCharToMultiByte(CP_UTF8, 0, utf16_str.c_str(), static_cast<int>(utf16_str.length()), nullptr,
                                           0, nullptr, nullptr);
  std::vector<char> utf8_buff(utf8_str_len + 1, 0);
  ::WideCharToMultiByte(CP_UTF8, 0, utf16_str.c_str(), static_cast<int>(utf16_str.length()), utf8_buff.data(),
                        static_cast<int>(utf8_buff.size() - 1), nullptr, nullptr);
  std::string utf8_str(utf8_buff.data());
  return utf8_str;
#else
  using convert_t = std::codecvt_utf8<wchar_t>;
  std::wstring_convert<convert_t> converter;
  return converter.to_bytes(utf16_str);
#endif
}

END_NAMESPACE_X_PLAT_LIB_NAME_BASE
