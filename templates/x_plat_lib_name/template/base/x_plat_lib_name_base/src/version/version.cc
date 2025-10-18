#include "x_plat_lib_name_base/version/version.h"

// os headers
#if defined(WIN32)
#include <Windows.h>
#endif

// stl headers
#include <filesystem>
#include <sstream>

// other headers
#include "x_plat_lib_name_base/log/logger.h"
#include "x_plat_lib_name_base/string/string_util.h"

#if defined(WIN32)
#pragma comment(lib, "version")
#endif

BEGIN_NAMESPACE_X_PLAT_LIB_NAME_BASE

namespace {
constexpr const char kVersionLogTag[] = "[version]";

std::filesystem::path GenerateFileSystemPath(const std::string& full_file_path) noexcept {
  std::filesystem::path fs_path;
  do {
    if (full_file_path.empty()) {
      break;
    }

    try {
      // try catch because of std::filesystem::u8path not noexcept
      // std::filesystem::path tmp_fs_path =
      // std::filesystem::u8path(full_file_path); c++17
      //   For portable pathname generation from Unicode strings, see u8path.
      // c++ 20
      //   path constructor supports creation from UTF-8 string when the source
      //   is a sequence of char8_t
      std::basic_string<char8_t> char8_full_file_path(full_file_path.begin(), full_file_path.end());
      std::filesystem::path tmp_fs_path(char8_full_file_path);
      fs_path = std::move(tmp_fs_path);
    } catch (const std::exception& e) {
      LOG_ERROR() << " Invalid path : " << full_file_path << ", error : " << e.what();
      break;
    }
  } while (false);

  return fs_path;
}
std::string GetAppFullPath() {
  static std::string app_full_path = "";
  if (!app_full_path.empty()) {
    return app_full_path;
  }

#if defined(WIN32)
  std::vector<WCHAR> buffer(MAX_PATH + 1, 0);
  DWORD required_len = ::GetModuleFileNameW(NULL, buffer.data(), static_cast<DWORD>(buffer.size() - 1));
  if (ERROR_INSUFFICIENT_BUFFER == ::GetLastError()) {
    buffer.resize(required_len + 1);
    required_len = ::GetModuleFileNameW(NULL, buffer.data(), static_cast<DWORD>(buffer.size() - 1));
  }
  std::wstring utf16_str(buffer.data());
  app_full_path = X_PLAT_LIB_NAME_BASE::StringUtil::Utf16ToUtf8(utf16_str);
#endif
  return app_full_path;
}
}  // namespace

std::string GetFileVersion(const std::string& full_file_path) {
  std::string file_version;
  do {
    if (full_file_path.empty()) {
      LOG_ERROR() << kVersionLogTag << "The path string empty";
      break;
    }
    std::filesystem::path fs_path = GenerateFileSystemPath(full_file_path);
    if (fs_path.empty()) {
      LOG_ERROR() << kVersionLogTag << "The path is empty";
      break;
    }
    std::error_code err_code;
    if (std::filesystem::is_regular_file(fs_path, err_code)) {
      LOG_ERROR() << "The file dons't exist: path=" << full_file_path;
      break;
    }
#if defined(WIN32)
    DWORD size = ::GetFileVersionInfoSizeW(fs_path.wstring().c_str(), NULL);
    if (size <= 0) {
      LOG_ERROR() << "GetFileVersionInfoSizeW failed: path=" << full_file_path;
      break;
    }

    std::vector<BYTE> data(size);
    if (!::GetFileVersionInfoW(fs_path.wstring().c_str(), NULL, size, data.data())) {
      LOG_ERROR() << "GetFileVersionInfoW failed: path=" << full_file_path;
      break;
    }

    UINT len = 0;
    VS_FIXEDFILEINFO* fixed_file_info = nullptr;
    if (FALSE == ::VerQueryValueW(data.data(), L"\\", reinterpret_cast<void**>(&fixed_file_info), &len)) {
      LOG_ERROR() << "VerQueryValueW failed: path=" << full_file_path;
      break;
    }
    int major = (fixed_file_info->dwProductVersionMS >> 16) & 0xfffff;
    int minor = (fixed_file_info->dwProductVersionMS >> 0) & 0xfffff;
    int patch = (fixed_file_info->dwProductVersionLS >> 16) & 0xfffff;
    int build = (fixed_file_info->dwProductVersionLS >> 0) & 0xfffff;
    std::stringstream ss;
    ss << major << "." << minor << "." << patch << "." << build;
    file_version = ss.str();
#endif
  } while (false);
  return file_version;
}
std::string GetAppVersion() {
  std::string app_full_path = GetAppFullPath();
  return GetFileVersion(app_full_path);
}
std::string GetSystemVersion() {
#if defined(WIN32)
  constexpr const char kCalcSystemVersionDllPath[] = "ntdll";
  // Get the full path to NTDLL.DLL std::vector<wchar_t> buffer(MAX_PATH + 1,
  // 0);
  std::vector<wchar_t> buffer(MAX_PATH + 1, 0);
  DWORD len = ::GetModuleFileNameW(::GetModuleHandleA(kCalcSystemVersionDllPath), buffer.data(),
                                   static_cast<DWORD>(buffer.size() - 1));
  DWORD retry_count = 0;
  while (len > buffer.size() - 1) {
    if (++retry_count > 5) {
      LOG_ERROR() << "Failed to get the file path of ntdll";
      return "";
    }
    buffer.resize(len + 1, 0);
    ::GetModuleFileNameW(::GetModuleHandleA(kCalcSystemVersionDllPath), buffer.data(),
                         static_cast<DWORD>(buffer.size() - 1));
  }

  std::wstring dll_utf16_path(buffer.data());
  std::string dll_utf8_path = X_PLAT_LIB_NAME_BASE::StringUtil::Utf16ToUtf8(dll_utf16_path);

  return GetFileVersion(dll_utf8_path);
#else
  return "";
#endif
}

END_NAMESPACE_X_PLAT_LIB_NAME_BASE
