#include "x_plat_lib_name_core_application.h"

// headers needed by cpp
#include <Windows.h>

#include "x_plat_lib_name_base/log/logger.h"
#include "x_plat_lib_name_base/string/string_util.h"

void XPlatLibNameCoreApplication::Quit() { ::PostQuitMessage(0); }

bool XPlatLibNameCoreApplication::OpenFolder(const std::string& folder_path) {
  std::string utf8_log_folder_path = X_PLAT_LIB_NAME_BASE::Logger::GetInstance()->GetLogFolder();
  std::wstring utf16_log_folder_path = X_PLAT_LIB_NAME_BASE::StringUtil::Utf8ToUtf16(utf8_log_folder_path);

  DWORD attributes = GetFileAttributes(utf16_log_folder_path.c_str());
  if (!(attributes != INVALID_FILE_ATTRIBUTES && (attributes & FILE_ATTRIBUTE_DIRECTORY))) {
    LOG_WARN() << " folder path not exist: " << folder_path;
    return false;
  }

  HINSTANCE hinst = ShellExecuteW(nullptr, L"explore", utf16_log_folder_path.c_str(), nullptr, nullptr, SW_SHOWNORMAL);
  INT_PTR hinst_ret = reinterpret_cast<INT_PTR>(hinst);
  if (!(hinst_ret > 32)) {
    LOG_INFO() << "open folder by ShellExecuteW failed: " << hinst_ret;
    return false;
  }
  return true;
}
