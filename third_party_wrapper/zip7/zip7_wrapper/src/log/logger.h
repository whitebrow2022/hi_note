#pragma once

#include <cstdint>
#include <sstream>
#include <string>

#include "7z_detail/cpp/common/my_string.h"
#include "7z_detail/cpp/common/my_windows.h"
#include "7z_detail/cpp/windows/prop_variant_conv.h"
#include "string/string_util.h"
#include "zip7_wrapper/log/zip7_log.h"

BEGIN_NAMESPACE_ZIP7_WRAPPER

class Logger {
 public:
  void Log(Zip7LogLevel log_level, const std::string& file_name, int32_t line, const std::string& func_name,
           const std::string& msg);

 public:
  static Logger* GetInstance();

 private:
  Logger();
  ~Logger();
};

class LogWritter final {
 public:
  LogWritter(Zip7LogLevel log_level, const char* file_name, int32_t line, const char* func_name)
      : log_level_(log_level),
        file_name_(file_name ? file_name : ""),
        line_(line),
        func_name_(func_name ? func_name : "") {}

  ~LogWritter() { Logger::GetInstance()->Log(log_level_, file_name_, line_, func_name_, oss_.str()); }

 public:
  template <typename T>
  inline LogWritter& operator<<(const T& obj) {
    oss_ << obj;
    return *this;
  }

  template <>
  inline LogWritter& operator<<(const std::wstring& wstr) {
    std::string str = StringUtil::Utf16ToUtf8(wstr);
    oss_ << str;
    return *this;
  }

  template <>
  inline LogWritter& operator<<(const UString& ustr) {
    std::string str = StringUtil::Utf16ToUtf8((const wchar_t*)ustr);
    oss_ << str;
    return *this;
  }

  template <>
  inline LogWritter& operator<<(const AString& astr) {
    std::string str = (const char*)astr;
    oss_ << str;
    return *this;
  }

  template <>
  inline LogWritter& operator<<(const FILETIME& ft) {
    std::string str;
    {
      char temp[64];
      if (ConvertUtcFileTimeToString(ft, temp, kTimestampPrintLevel_SEC)) {
        str = temp;
      }
    }
    oss_ << str;
    return *this;
  }

 private:
  Zip7LogLevel log_level_{Zip7LogLevel::kInfoLogLevel};
  std::string file_name_;
  int32_t line_{0};
  std::string func_name_;
  std::ostringstream oss_;
};

END_NAMESPACE_ZIP7_WRAPPER

#define LOG_XXX(log_level) ZIP7_WRAPPER::LogWritter(log_level, __FILE__, __LINE__, __FUNCTION__)

#define LOG_TRACE() LOG_XXX(ZIP7_WRAPPER::Zip7LogLevel::kTraceLogLevel)
#define LOG_DEBUG() LOG_XXX(ZIP7_WRAPPER::Zip7LogLevel::kDebugLogLevel)
#define LOG_INFO() LOG_XXX(ZIP7_WRAPPER::Zip7LogLevel::kInfoLogLevel)
#define LOG_WARN() LOG_XXX(ZIP7_WRAPPER::Zip7LogLevel::kWarnLogLevel)
#define LOG_ERROR() LOG_XXX(ZIP7_WRAPPER::Zip7LogLevel::kErrorLogLevel)
#define LOG_CRITICAL() LOG_XXX(ZIP7_WRAPPER::Zip7LogLevel::kCriticalLogLevel)
