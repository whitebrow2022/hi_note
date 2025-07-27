#pragma once

#include "spdlog_wrapper/spdlog_wrapper_export.h"

// stl
#include <cstdint>
#include <sstream>
#include <string>

BEGIN_NAMESPACE_SPDLOG_WRAPPER

class SPDLOG_WRAPPER_API SpdLogLogger {
 public:
  enum LogLevel {
    kTraceLogLevel = 0,
    kDebugLogLevel,
    kInfoLogLevel,
    kWarnLogLevel,
    kErrorLogLevel,
    kCriticalLogLevel,
  };

 public:
  void InitLog(const std::string& log_file_path, LogLevel log_level = LogLevel::kTraceLogLevel);
  void UnInitLog();
  bool IsInited() const;
  SpdLogLogger::LogLevel GetLogLevel() const;
  std::string GetLogFolder() const;
  void Destroy();

 public:
  void Log(SpdLogLogger::LogLevel log_level, const std::string& file_name, int32_t line, const std::string& func_name,
           const std::string& msg);

 public:
  static SpdLogLogger* GetInstance();

 private:
  SpdLogLogger();
  ~SpdLogLogger();

 private:
  class Impl;

 private:
  Impl* impl_{nullptr};
};

using SpdLogHandleFunc = void (*)(SpdLogLogger::LogLevel log_level, const std::string& file_name, int32_t line,
                                  const std::string& func_name, const std::string& msg);

SPDLOG_WRAPPER_API void SpdLogHandler(SpdLogLogger::LogLevel log_level, const std::string& file_name, int32_t line,
                                      const std::string& func_name, const std::string& msg);

END_NAMESPACE_SPDLOG_WRAPPER

namespace {
class LogWritter final {
 public:
  LogWritter(SPDLOG_WRAPPER::SpdLogLogger::LogLevel log_level, const char* file_name, int32_t line,
             const char* func_name, SPDLOG_WRAPPER::SpdLogHandleFunc log_handler)
      : log_level_(log_level),
        file_name_(file_name ? file_name : ""),
        line_(line),
        func_name_(func_name ? func_name : ""),
        log_handler_(log_handler) {}

  ~LogWritter() {
    if (log_level_ < SPDLOG_WRAPPER::SpdLogLogger::GetInstance()->GetLogLevel()) {
      return;
    }
    if (log_handler_) {
      log_handler_(log_level_, file_name_, line_, func_name_, oss_.str());
    }
  }

 public:
  template <typename T>
  inline LogWritter& operator<<(const T& obj) {
    if (log_level_ < SPDLOG_WRAPPER::SpdLogLogger::GetInstance()->GetLogLevel()) {
      return *this;
    }

    oss_ << obj;
    return *this;
  }

 private:
  SPDLOG_WRAPPER::SpdLogLogger::LogLevel log_level_;
  std::string file_name_;
  int32_t line_{0};
  std::string func_name_;
  SPDLOG_WRAPPER::SpdLogHandleFunc log_handler_;
  std::ostringstream oss_;
};
}  // namespace

#define LOG_XXX(log_level) LogWritter(log_level, __FILE__, __LINE__, __FUNCTION__, SPDLOG_WRAPPER::SpdLogHandler)

#define LOG_TRACE() LOG_XXX(SPDLOG_WRAPPER::SpdLogLogger::LogLevel::kTraceLogLevel)
#define LOG_DEBUG() LOG_XXX(SPDLOG_WRAPPER::SpdLogLogger::LogLevel::kDebugLogLevel)
#define LOG_INFO() LOG_XXX(SPDLOG_WRAPPER::SpdLogLogger::LogLevel::kInfoLogLevel)
#define LOG_WARN() LOG_XXX(SPDLOG_WRAPPER::SpdLogLogger::LogLevel::kWarnLogLevel)
#define LOG_ERROR() LOG_XXX(SPDLOG_WRAPPER::SpdLogLogger::LogLevel::kErrorLogLevel)
#define LOG_CRITICAL() LOG_XXX(SPDLOG_WRAPPER::SpdLogLogger::LogLevel::kCriticalLogLevel)
