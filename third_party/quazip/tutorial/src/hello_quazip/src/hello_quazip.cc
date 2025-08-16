#include "hello_quazip.h"

// stl
#include <iostream>

// spdlog
#include "spdlog_wrapper/log/logger.h"

//
#include "quazip_wrapper/quazip_wrapper.h"

void DoWork() {
  LOG_INFO() << "begin: ";
  {
    std::string app_exe_dir = GetAppExeDir();
    std::string app_exe_name = GetAppExeName();

    std::string src_file_path = app_exe_dir + "\\" + app_exe_name;
    std::string dest_file_path = app_exe_dir + "\\" + app_exe_name + "_z";

    std::string dest_file_path2 = app_exe_dir + "\\" + app_exe_name + "tmp.exe";

    do {
      LOG_INFO() << "Compress begin: from " << src_file_path << " to " << dest_file_path;
      QUAZIP_WRAPPER::QuazipErrorCode zret = QUAZIP_WRAPPER::CompressFile(src_file_path, dest_file_path);
      if (zret != QUAZIP_WRAPPER::kOkQuazipError) {
        LOG_ERROR() << "Compress failed: from " << src_file_path << " to " << dest_file_path;
        break;
      }
      LOG_INFO() << "Compress success: from " << src_file_path << " to " << dest_file_path;
      LOG_INFO() << "Decompress begin: from " << dest_file_path << " to " << dest_file_path2;
      zret = QUAZIP_WRAPPER::DecompressFile(dest_file_path, dest_file_path2);
      if (zret != QUAZIP_WRAPPER::kOkQuazipError) {
        LOG_ERROR() << "Decompress failed: from " << dest_file_path << " to " << dest_file_path2;
        break;
      }
      LOG_INFO() << "Decompress success: from " << dest_file_path << " to " << dest_file_path2;
    } while (false);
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
