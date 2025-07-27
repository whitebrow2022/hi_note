#include "logger.h"

#include <mutex>

BEGIN_NAMESPACE_ZIP7_WRAPPER

namespace {
Zip7LogHandlerFunc g_external_log_handler = nullptr;

Logger* logger = nullptr;
std::mutex logger_mutex;
}  // namespace

ZIP7_WRAPPER_API void InstallZip7LogHandler(Zip7LogHandlerFunc log_handler) { g_external_log_handler = log_handler; }

void Logger::Log(Zip7LogLevel log_level, const std::string& file_name, int32_t line, const std::string& func_name,
                 const std::string& msg) {
  if (!g_external_log_handler) {
    return;
  }

  g_external_log_handler(log_level, file_name, line, func_name, msg);
}

Logger* Logger::GetInstance() {
  if (logger == nullptr) {
    std::lock_guard<std::mutex> lock(logger_mutex);
    if (logger == nullptr) {
      logger = new Logger();
    }
  }
  return logger;
}

Logger::Logger() {}
Logger::~Logger() {}

END_NAMESPACE_ZIP7_WRAPPER
