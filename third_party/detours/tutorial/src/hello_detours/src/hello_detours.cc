#include "hello_detours.h"

// stl
#include <iostream>

// spdlog
#include "spdlog_wrapper/log/logger.h"

//
#include <Windows.h>

//
#include "detours_wrapper/detours_wrapper.h"

//
#include "hello_thread.h"

namespace {
class FooThread : public HelloThread {
 public:
  virtual void Run() override {
    LOG_INFO() << "begin:";
    {
      ::Sleep(10 * 1000);
    }
    LOG_INFO() << "end.";
  }
};
}  // namespace

void DoWork() {
  LOG_INFO() << "begin: ";
  DETOURS_WRAPPER::InitHook();
  {
    FooThread foo_thread;
    foo_thread.Start();
    foo_thread.Wait();
  }
  DETOURS_WRAPPER::UninitHook();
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
  log_full_path += "hello_detours.log";
  SPDLOG_WRAPPER::SpdLogLogger::GetInstance()->InitLog(log_full_path);

  DoWork();

  SPDLOG_WRAPPER::SpdLogLogger::GetInstance()->UnInitLog();
  return 0;
}
