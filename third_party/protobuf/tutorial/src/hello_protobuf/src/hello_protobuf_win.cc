#include "hello_protobuf.h"

// win api
#include <Windows.h>

// stl
#include <string>
#include <vector>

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

std::string GetAppCacheDir() { return GetAppExeDir(); }

std::string GetAppExeDir() {
  WCHAR path[MAX_PATH];
  GetModuleFileNameW(NULL, path, MAX_PATH);
  std::wstring exe_path(path);
  std::wstring exe_dir_path = exe_path.substr(0, exe_path.find_last_of(L"\\"));
  std::string u8_exe_dir_path = Utf16ToUtf8(exe_dir_path);
  return u8_exe_dir_path;
}

std::string GetAppExeName() {
  WCHAR path[MAX_PATH];
  GetModuleFileNameW(NULL, path, MAX_PATH);
  std::wstring exe_path(path);
  size_t file_name_pos = exe_path.find_last_of(L"\\");
  std::wstring exe_name = exe_path.substr(file_name_pos + 1, exe_path.size() - (file_name_pos + 1));
  std::string u8_exe_name = Utf16ToUtf8(exe_name);
  return u8_exe_name;
}
