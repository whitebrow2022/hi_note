#pragma once

#include <cstdint>
#include <sstream>
#include <string>

class Zip7LoggerImpl;
class Zip7Logger {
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
  Zip7Logger::LogLevel GetLogLevel() const;
  std::string GetLogFolder() const;
  void Destroy();

 public:
  void Log(Zip7Logger::LogLevel log_level, const std::string& file_name, int32_t line, const std::string& func_name,
           const std::string& msg);

 public:
  static Zip7Logger* GetInstance();

 private:
  Zip7Logger();
  ~Zip7Logger();

 private:
  Zip7LoggerImpl* impl_{nullptr};
};

using Zip7LogHandleFunc = void (*)(Zip7Logger::LogLevel log_level, const std::string& file_name, int32_t line,
                                   const std::string& func_name, const std::string& msg);

void Zip7LogHandler(Zip7Logger::LogLevel log_level, const std::string& file_name, int32_t line,
                    const std::string& func_name, const std::string& msg);

class Zip7LogWritter final {
 public:
  Zip7LogWritter(Zip7Logger::LogLevel log_level, const char* file_name, int32_t line, const char* func_name,
                 Zip7LogHandleFunc log_handler)
      : log_level_(log_level),
        file_name_(file_name ? file_name : ""),
        line_(line),
        func_name_(func_name ? func_name : ""),
        log_handler_(log_handler) {}

  ~Zip7LogWritter() {
    if (log_level_ < Zip7Logger::GetInstance()->GetLogLevel()) {
      return;
    }
    if (log_handler_) {
      log_handler_(log_level_, file_name_, line_, func_name_, oss_.str());
    }
  }

 public:
  template <typename T>
  inline Zip7LogWritter& operator<<(const T& obj) {
    if (log_level_ < Zip7Logger::GetInstance()->GetLogLevel()) {
      return *this;
    }

    oss_ << obj;
    return *this;
  }

 private:
  Zip7Logger::LogLevel log_level_;
  std::string file_name_;
  int32_t line_;
  std::string func_name_;
  Zip7LogHandleFunc log_handler_;
  std::ostringstream oss_;
};

#define LOG_XXX(log_level) Zip7LogWritter(log_level, __FILE__, __LINE__, __FUNCTION__, Zip7LogHandler)

#define LOG_TRACE() LOG_XXX(Zip7Logger::LogLevel::kTraceLogLevel)
#define LOG_DEBUG() LOG_XXX(Zip7Logger::LogLevel::kDebugLogLevel)
#define LOG_INFO() LOG_XXX(Zip7Logger::LogLevel::kInfoLogLevel)
#define LOG_WARN() LOG_XXX(Zip7Logger::LogLevel::kWarnLogLevel)
#define LOG_ERROR() LOG_XXX(Zip7Logger::LogLevel::kErrorLogLevel)
#define LOG_CRITICAL() LOG_XXX(Zip7Logger::LogLevel::kCriticalLogLevel)
