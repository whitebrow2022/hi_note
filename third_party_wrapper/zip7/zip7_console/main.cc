// windows headers
#include <Windows.h>

// std headers
#include <string>
#include <vector>

// 7z headers
#include "zip7_logger.h"
#include "zip7_wrapper/log/zip7_log.h"
#include "zip7_wrapper/zip7_compressor.h"
#include "zip7_wrapper/zip7_extractor.h"
#include "zip7_wrapper/zip7_lister.h"
#include "zip7_wrapper/zip7_wrapper.h"

namespace {
std::string Utf16ToUtf8(const std::wstring& utf16_str) {
#if defined(WIN32)
  int utf8_str_len = ::WideCharToMultiByte(CP_UTF8, 0, utf16_str.c_str(), static_cast<int>(utf16_str.length()), nullptr,
                                           0, nullptr, nullptr);
  std::vector<char> utf8_buff(utf8_str_len + 1, 0);
  ::WideCharToMultiByte(CP_UTF8, 0, utf16_str.c_str(), static_cast<int>(utf16_str.length()), utf8_buff.data(),
                        static_cast<int>(utf8_buff.size() - 1), nullptr, nullptr);
  std::string utf8_str(utf8_buff.data());
  return utf8_str;
#else
  using convert_t = std::codecvt_utf8<wchar_t>;
  std::wstring_convert<convert_t> converter;
  return converter.to_bytes(utf16_str);
#endif
}
}  // namespace

namespace {

void Zip7LogHandler(ZIP7_WRAPPER::Zip7LogLevel log_level_param, const std::string& file_name, int32_t line,
                    const std::string& func_name, const std::string& msg) {
  Zip7Logger::LogLevel log_level = Zip7Logger::LogLevel::kTraceLogLevel;
  switch (log_level_param) {
    case ZIP7_WRAPPER::Zip7LogLevel::kDebugLogLevel:
      log_level = Zip7Logger::LogLevel::kDebugLogLevel;
      break;
    case ZIP7_WRAPPER::Zip7LogLevel::kInfoLogLevel:
      log_level = Zip7Logger::LogLevel::kInfoLogLevel;
      break;
    case ZIP7_WRAPPER::Zip7LogLevel::kWarnLogLevel:
      log_level = Zip7Logger::LogLevel::kWarnLogLevel;
      break;
    case ZIP7_WRAPPER::Zip7LogLevel::kCriticalLogLevel: {
      log_level = Zip7Logger::LogLevel::kCriticalLogLevel;
    } break;
    case ZIP7_WRAPPER::Zip7LogLevel::kErrorLogLevel:
      log_level = Zip7Logger::LogLevel::kErrorLogLevel;
      break;
    default:
      break;
  }

  Zip7Logger::GetInstance()->Log(log_level, file_name, line, func_name, msg);
}
}  // namespace

int main() {
  // Init log
  {
    WCHAR path[MAX_PATH];
    GetModuleFileNameW(NULL, path, MAX_PATH);
    std::wstring exe_path(path);
    std::wstring exe_dir_path = exe_path.substr(0, exe_path.find_last_of(L"\\"));
    // Init Log
    std::string u8_exe_dir_path = Utf16ToUtf8(exe_dir_path);
    std::string log_full_path = u8_exe_dir_path + "\\zip7_console.log";
    Zip7Logger::GetInstance()->InitLog(log_full_path);
    ZIP7_WRAPPER::InstallZip7LogHandler(Zip7LogHandler);
  }

  std::string zip_dll_path = R"()";
  ZIP7_WRAPPER::InitZip7(zip_dll_path);

  std::string src_zip_path = ZIP_FULL_PATH;
  std::string dst_zip_path = R"(tmp_dst)";
  std::string src_dir = R"(tmp_src)";

  ZIP7_WRAPPER::Zip7Extractor extractor;
  bool ret = extractor.ExtractArchive(src_zip_path, src_dir);
  if (!ret) {
    LOG_WARN() << "ExtractArchive failed: " << src_zip_path << " to " << src_dir;
  }

  ZIP7_WRAPPER::ZipCompressor compressor;
  ret = compressor.CompressArchive(src_dir, dst_zip_path, nullptr);
  if (!ret) {
    LOG_WARN() << "CompressArchive failed: " << src_dir << " to " << dst_zip_path;
  }
  ZIP7_WRAPPER::Zip7Lister lister;
  lister.ListArchive(dst_zip_path);
  LOG_INFO() << dst_zip_path << " archive size: " << lister.GetArchiveSize();

  Zip7Logger::GetInstance()->UnInitLog();
  return 0;
}
