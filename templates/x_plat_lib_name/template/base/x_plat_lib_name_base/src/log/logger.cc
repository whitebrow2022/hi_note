#include "x_plat_lib_name_base/log/logger.h"

#include <filesystem>
#include <mutex>

#if defined(WIN32)
#define SPDLOG_WCHAR_FILENAMES
#endif

#include "x_plat_lib_name_base/string/string_util.h"

#pragma warning(push)
#pragma warning(disable : 4389)
#include "spdlog/async.h"
#include "spdlog/sinks/basic_file_sink.h"
#include "spdlog/sinks/msvc_sink.h"
#include "spdlog/sinks/rotating_file_sink.h"
#include "spdlog/spdlog.h"
#pragma warning(pop)

#pragma warning(disable : 4996)

BEGIN_NAMESPACE_X_PLAT_LIB_NAME_BASE

namespace {
Logger* logger = nullptr;
std::mutex logger_mutex;

constexpr const int kMaxFileNameCodeLineLen = 30;
std::string GenerateNewStrFromFileNameAndCodeLine(const std::string& full_file_name, int32_t code_line) {
  std::string fncl_str;
  std::ostringstream oss;
  std::string file_name_str = full_file_name;
  auto last_backslash_pos = file_name_str.rfind('\\');
  auto last_slash_pos = file_name_str.rfind('/');
  size_t pos = std::string::npos;
  if (last_backslash_pos != std::string::npos) {
    pos = last_backslash_pos;
  }
  if (last_slash_pos != std::string::npos) {
    if (pos == std::string::npos) {
      pos = last_slash_pos;
    } else if (pos < last_slash_pos) {
      pos = last_slash_pos;
    }
  }
  file_name_str = file_name_str.substr(pos + 1);
  oss << file_name_str << ":" << code_line;
  fncl_str = oss.str();
  // if (fncl_str.length() > kMaxFileNameCodeLineLen) {
  //   fncl_str = fncl_str.replace(
  //       3, (fncl_str.length() - (kMaxFileNameCodeLineLen - 3)), "...");
  // }
  return fncl_str;
}

std::string GenerateOutputLogMsg(const std::string& file_name, int32_t code_line, const std::string& func_name,
                                 const std::string& content) {
  auto file_name_code_line = GenerateNewStrFromFileNameAndCodeLine(file_name, code_line);
  std::ostringstream oss;
#if 0
  //oss << std::left;
  //auto old_flags = oss.flags();
  //oss << "[" << std::setw(kMaxFileNameCodeLineLen) << file_name_code_line;
  //oss.flags(old_flags);
#else
  oss << "[" << file_name_code_line;
#endif
  oss << "][" << func_name;
  oss << "]:" << content;
  return oss.str();
}
}  // namespace

class Logger::LoggerImpl {
 public:
  void InitLog(const std::string& log_file_path, Logger::LogLevel log_level) {
    if (inited_) {
      return;
    }

    inited_ = true;
    log_level_ = log_level;
    log_file_path_ = log_file_path;

    std::filesystem::path log_full_path = std::filesystem::u8path(log_file_path_);
    std::string log_file_name = reinterpret_cast<const char*>(log_full_path.filename().u8string().c_str());
    std::string log_dir = reinterpret_cast<const char*>(log_full_path.parent_path().u8string().c_str());
    std::error_code err_code;
    if (!(std::filesystem::exists(log_full_path.parent_path(), err_code))) {
      inited_ = false;
      return;
    }

    log_file_name_ = log_file_name;
    log_folder_path_ = log_dir;

    constexpr const int kLogRotationSize = 20 * 1024 * 1024;  // 20M
    constexpr const int kMaxLogFileCount = 10;                // 10
#if defined(WIN32)
    auto rotate_file_sink = std::make_shared<spdlog::sinks::rotating_file_sink_mt>(log_full_path.wstring(),
                                                                                   kLogRotationSize, kMaxLogFileCount);
#else
    auto rotate_file_sink = std::make_shared<spdlog::sinks::rotating_file_sink_mt>(log_full_path.string(),
                                                                                   kLogRotationSize, kMaxLogFileCount);
#endif

#if 1
    std::vector<spdlog::sink_ptr> sinks;
    sinks.push_back(rotate_file_sink);
#if defined(WIN32)
    sinks.push_back(std::make_shared<spdlog::sinks::msvc_sink_mt>());
#endif
    spdlog::init_thread_pool(8192, 1);
    auto default_logger =
        std::make_shared<spdlog::async_logger>("Main", begin(sinks), end(sinks), spdlog::thread_pool());
    spdlog::set_default_logger(default_logger);
#else
    auto default_logger = spdlog::default_logger();
    default_logger->sinks().clear();
    default_logger->sinks().emplace_back(std::move(rotate_file_sink));
#endif
    default_logger->set_level(static_cast<spdlog::level::level_enum>(spdlog::level::trace));
    default_logger->flush_on(static_cast<spdlog::level::level_enum>(spdlog::level::trace));
    default_logger->set_pattern("[%Y-%m-%d %H:%M:%S.%e %z][%P:%t][%l]%v");

    spdlog::info("");
    spdlog::info("");
    spdlog::info("");
    spdlog::info("");
    spdlog::info("");
    spdlog::info("");
    spdlog::info("********************* Log Begin *********************");
  }
  void UnInitLog() {
    if (!inited_) {
      return;
    }
    spdlog::info("********************* Log End *********************");
    inited_ = false;
    spdlog::flush_on(spdlog::level::trace);
    spdlog::drop_all();
    spdlog::shutdown();
  }
  bool IsInited() const { return inited_; }
  Logger::LogLevel GetLogLevel() const { return log_level_; }
  std::string GetLogFolder() const { return log_folder_path_; }

 private:
  Logger::LogLevel log_level_{Logger::LogLevel::kTraceLogLevel};
  bool inited_{false};
  std::string log_file_path_;
  std::string log_folder_path_;
  std::string log_file_name_;
};

std::string Logger::GetDefaultLogDirPath() {
  std::string log_full_dir = "";
#if defined(WIN32)
  WCHAR path[MAX_PATH];
  GetModuleFileNameW(NULL, path, MAX_PATH);
  std::wstring exe_path(path);
  std::wstring exe_dir_path = exe_path.substr(0, exe_path.find_last_of(L"\\"));
  // Init Log
  std::string u8_exe_dir_path = X_PLAT_LIB_NAME_BASE::StringUtil::Utf16ToUtf8(exe_dir_path);
  log_full_dir = u8_exe_dir_path;
#else
#endif
  return log_full_dir;
}

void Logger::InitLog(const std::string& log_file_path, Logger::LogLevel log_level) {
  impl_->InitLog(log_file_path, log_level);
}
void Logger::UnInitLog() { impl_->UnInitLog(); }
Logger::LogLevel Logger::GetLogLevel() const { return impl_->GetLogLevel(); }
std::string Logger::GetLogFolder() const { return impl_->GetLogFolder(); }
void Logger::Destroy() {
  if (logger) {
    delete logger;
  }
  logger = nullptr;
  return;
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

Logger::Logger() : impl_(new LoggerImpl()) {}
Logger::~Logger() {
  if (impl_) {
    delete impl_;
  }
}

void Logger::Log(Logger::LogLevel log_level, const std::string& file_name, int32_t line, const std::string& func_name,
                 const std::string& msg) {
  if (!impl_->IsInited()) {
    return;
  }

  spdlog::level::level_enum lvl;
  switch (log_level) {
    case Logger::LogLevel::kTraceLogLevel:
      lvl = spdlog::level::trace;
      break;
    case Logger::LogLevel::kDebugLogLevel:
      lvl = spdlog::level::debug;
      break;
    case Logger::LogLevel::kInfoLogLevel:
      lvl = spdlog::level::info;
      break;
    case Logger::LogLevel::kWarnLogLevel:
      lvl = spdlog::level::warn;
      break;
    case Logger::LogLevel::kErrorLogLevel:
      lvl = spdlog::level::err;
      break;
    case Logger::LogLevel::kCriticalLogLevel:
      lvl = spdlog::level::critical;
      break;
    default:
      return;
  }

#if 0
  // Why source_loc not worked
  spdlog::source_loc loc{file_name.c_str(), line, func_name.c_str()};
  spdlog::log(loc, lvl, msg);
#else
  auto log_msg = GenerateOutputLogMsg(file_name, line, func_name, msg);
  spdlog::log(lvl, log_msg);
#endif
}

END_NAMESPACE_X_PLAT_LIB_NAME_BASE
