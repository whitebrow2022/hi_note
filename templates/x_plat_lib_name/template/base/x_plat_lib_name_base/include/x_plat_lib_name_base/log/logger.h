#pragma once

#include <cstdint>
#include <sstream>
#include <string>

#include "x_plat_lib_name_base/x_plat_lib_name_base_export.h"

BEGIN_NAMESPACE_X_PLAT_LIB_NAME_BASE

class X_PLAT_LIB_NAME_BASE_API Logger {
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
  static std::string GetDefaultLogDirPath();

 public:
  void InitLog(const std::string& log_file_path, LogLevel log_level = LogLevel::kTraceLogLevel);
  void UnInitLog();
  Logger::LogLevel GetLogLevel() const;
  std::string GetLogFolder() const;
  void Destroy();

 public:
  void Log(Logger::LogLevel log_level, const std::string& file_name, int32_t line, const std::string& func_name,
           const std::string& msg);

 public:
  static Logger* GetInstance();

 private:
  Logger();
  ~Logger();

 private:
  class LoggerImpl;
  LoggerImpl* impl_{nullptr};
};

class LogWritter final {
 public:
  LogWritter(Logger::LogLevel log_level, const char* file_name, int32_t line, const char* func_name)
      : log_level_(log_level),
        file_name_(file_name ? file_name : ""),
        line_(line),
        func_name_(func_name ? func_name : "") {}

  ~LogWritter() {
    if (log_level_ < Logger::GetInstance()->GetLogLevel()) {
      return;
    }

    Logger::GetInstance()->Log(log_level_, file_name_, line_, func_name_, oss_.str());
  }

 public:
  template <typename T>
  inline LogWritter& operator<<(const T& obj) {
    if (log_level_ < Logger::GetInstance()->GetLogLevel()) {
      return *this;
    }

    oss_ << obj;
    return *this;
  }

 private:
  Logger::LogLevel log_level_{Logger::LogLevel::kInfoLogLevel};
  std::string file_name_;
  int32_t line_{0};
  std::string func_name_;
  std::ostringstream oss_;
};

END_NAMESPACE_X_PLAT_LIB_NAME_BASE

#define LOG_XXX(log_level) X_PLAT_LIB_NAME_BASE::LogWritter(log_level, __FILE__, __LINE__, __FUNCTION__)

#define LOG_TRACE() LOG_XXX(X_PLAT_LIB_NAME_BASE::Logger::LogLevel::kTraceLogLevel)
#define LOG_DEBUG() LOG_XXX(X_PLAT_LIB_NAME_BASE::Logger::LogLevel::kDebugLogLevel)
#define LOG_INFO() LOG_XXX(X_PLAT_LIB_NAME_BASE::Logger::LogLevel::kInfoLogLevel)
#define LOG_WARN() LOG_XXX(X_PLAT_LIB_NAME_BASE::Logger::LogLevel::kWarnLogLevel)
#define LOG_ERROR() LOG_XXX(X_PLAT_LIB_NAME_BASE::Logger::LogLevel::kErrorLogLevel)
#define LOG_CRITICAL() LOG_XXX(X_PLAT_LIB_NAME_BASE::Logger::LogLevel::kCriticalLogLevel)
