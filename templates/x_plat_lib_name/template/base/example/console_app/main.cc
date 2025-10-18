#if defined(WIN32)
// windows headers
#include <Windows.h>
#endif

// std headers
#include <iostream>
#include <string>

//
#include "x_plat_lib_name_base/log/logger.h"
#include "x_plat_lib_name_base/string/string_util.h"
#include "x_plat_lib_name_base/x_plat_lib_name_base.h"

//
#include "example.h"

namespace {

std::string GetLogPath() {
  std::string log_full_path = "console_app.log";
#if defined(WIN32)
  WCHAR path[MAX_PATH];
  GetModuleFileNameW(NULL, path, MAX_PATH);
  std::wstring exe_path(path);
  std::wstring exe_dir_path = exe_path.substr(0, exe_path.find_last_of(L"\\"));
  // Init Log
  std::string u8_exe_dir_path = X_PLAT_LIB_NAME_BASE::StringUtil::Utf16ToUtf8(exe_dir_path);
  log_full_path = u8_exe_dir_path + "/" + log_full_path;
#else
#endif
  return log_full_path;
}

}  // namespace

int main() {
  X_PLAT_LIB_NAME_BASE::Logger::GetInstance()->InitLog(GetLogPath());

  std::string lib_version = X_PLAT_LIB_NAME_BASE::GetVersion();
  std::cout << lib_version << std::endl;
  LOG_INFO() << "base lib version: " << lib_version;

  X_PLAT_LIB_NAME_BASE::Logger::GetInstance()->UnInitLog();
  return 0;
}
