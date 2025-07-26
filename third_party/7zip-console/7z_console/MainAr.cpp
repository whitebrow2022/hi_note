// windows headers
#include <Windows.h>

// std headers
#include <vector>
#include <string>

// 7z headers
#include "CPP/7zip/UI/Console/MainAr.h"

namespace {
std::string Utf16ToUtf8(const std::wstring& utf16_str) {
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
}

int main()
{
  InitMainAr();

  std::vector<std::string> argLists;
  int argc = 0;
  LPWSTR* argv = CommandLineToArgvW(GetCommandLineW(), &argc);
  for (int i = 0; i < argc; i++) {
    std::wstring utf16str = argv[i];
    std::string utf8str = Utf16ToUtf8(utf16str);
    argLists.push_back(utf8str);
  }
  if (argLists.size() > 0) {
    ExecuteMainAr(argLists);
  }
  UnInitMainAr();
  return 0;
}
