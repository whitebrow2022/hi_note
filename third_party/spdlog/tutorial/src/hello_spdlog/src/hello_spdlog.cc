#include "hello_spdlog.h"

// stl
#include <iostream>

// spdlog
#include "spdlog_wrapper/log/logger.h"

void DoWork() {
  LOG_TRACE() << "trace begin: ";
  LOG_TRACE() << "trace end";
  LOG_DEBUG() << "debug begin: ";
  LOG_DEBUG() << "debug end";
  LOG_INFO() << "info begin: ";
  LOG_INFO() << "info end";
  LOG_WARN() << "warn begin: ";
  LOG_WARN() << "warn end";
  LOG_ERROR() << "error begin: ";
  LOG_ERROR() << "error end";
  LOG_CRITICAL() << "critical begin: ";
  LOG_CRITICAL() << "critical end";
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
  log_full_path += "hello_spdlog.log";
  SPDLOG_WRAPPER::SpdLogLogger::GetInstance()->InitLog(log_full_path);

  DoWork();

  SPDLOG_WRAPPER::SpdLogLogger::GetInstance()->UnInitLog();
  return 0;
}
