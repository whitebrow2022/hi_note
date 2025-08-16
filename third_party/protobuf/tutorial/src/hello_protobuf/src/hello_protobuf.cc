#include "hello_protobuf.h"

// stl
#include <iostream>

// spdlog
#include "spdlog_wrapper/log/logger.h"

//
#include "protobuf_wrapper/protobuf_wrapper.h"

void DoWork() {
  LOG_INFO() << "begin: ";
  {
    PROTOBUF_WRAPPER::TestSimpleProto();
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
