#pragma once

#include <string>

std::string Utf16ToUtf8(const std::wstring& utf16_str);
std::wstring Utf8ToUtf16(const std::string& utf8_str);

class HelloCoreApplication {
 public:
  static void Quit();
  static bool OpenFolder(const std::string& folder_path);
};
