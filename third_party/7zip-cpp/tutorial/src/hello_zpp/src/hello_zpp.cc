#include "hello_zpp.h"

// stl
#include <iostream>

// spdlog
#include "spdlog_wrapper/log/logger.h"

//
#include "zpp_wrapper/zpp_wrapper.h"

void DoWork() {
  LOG_INFO() << "begin: ";
  {
    std::string app_exe_dir = GetAppExeDir();
    std::string app_exe_name = GetAppExeName();

    std::string src_file_path = app_exe_dir + "\\" + app_exe_name;
    ZPP_WRAPPER::Test7zpp(src_file_path, app_exe_dir);
  }
  LOG_INFO() << "end";
}

int main() {
  // init log
  std::string app_cache_dir = GetAppCacheDir();
  std::string log_full_path = app_cache_dir;
#if defined(WIN32)
  log_full_path += "\\";
#else
  log_full_path += "/";
#endif
  log_full_path += "hello_zlib.log";
  SPDLOG_WRAPPER::SpdLogLogger::GetInstance()->InitLog(log_full_path);

  DoWork();

  SPDLOG_WRAPPER::SpdLogLogger::GetInstance()->UnInitLog();
  return 0;
}
