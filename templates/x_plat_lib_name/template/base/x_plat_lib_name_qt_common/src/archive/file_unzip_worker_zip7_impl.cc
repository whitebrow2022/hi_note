#include "file_unzip_worker_zip7_impl.h"

// qt
#include <QFileInfo>

// zip7
#include "zip7_wrapper/log/zip7_log.h"
#include "zip7_wrapper/zip7_extractor.h"
#include "zip7_wrapper/zip7_lister.h"

// base
#include "x_plat_lib_name_base/log/logger.h"

namespace {
bool g_zip7_inited = false;

void Zip7LogHandler(ZIP7_WRAPPER::Zip7LogLevel log_level_param, const std::string& file_name, int32_t line,
                    const std::string& func_name, const std::string& msg) {
  X_PLAT_LIB_NAME_BASE::Logger::LogLevel log_level = X_PLAT_LIB_NAME_BASE::Logger::LogLevel::kTraceLogLevel;
  switch (log_level_param) {
    case ZIP7_WRAPPER::Zip7LogLevel::kDebugLogLevel:
      log_level = X_PLAT_LIB_NAME_BASE::Logger ::LogLevel::kDebugLogLevel;
      break;
    case ZIP7_WRAPPER::Zip7LogLevel::kInfoLogLevel:
      log_level = X_PLAT_LIB_NAME_BASE::Logger::LogLevel::kInfoLogLevel;
      break;
    case ZIP7_WRAPPER::Zip7LogLevel::kWarnLogLevel:
      log_level = X_PLAT_LIB_NAME_BASE::Logger::LogLevel::kWarnLogLevel;
      break;
    case ZIP7_WRAPPER::Zip7LogLevel::kCriticalLogLevel: {
      log_level = X_PLAT_LIB_NAME_BASE::Logger::LogLevel::kCriticalLogLevel;
    } break;
    case ZIP7_WRAPPER::Zip7LogLevel::kErrorLogLevel:
      log_level = X_PLAT_LIB_NAME_BASE::Logger::LogLevel::kErrorLogLevel;
      break;
    default:
      break;
  }

  X_PLAT_LIB_NAME_BASE::Logger::GetInstance()->Log(log_level, file_name, line, func_name, msg);
}
}  // namespace

void FileUnzipWorkerZip7Impl::Init() {
  if (g_zip7_inited) {
    return;
  }
  g_zip7_inited = true;
  ZIP7_WRAPPER::InstallZip7LogHandler(Zip7LogHandler);
}
void FileUnzipWorkerZip7Impl::UnInit() {
  if (!g_zip7_inited) {
    return;
  }
  ZIP7_WRAPPER::InstallZip7LogHandler(nullptr);
}

FileUnzipWorkerZip7Impl::FileUnzipWorkerZip7Impl(QObject* parent) : FileUnzipWorkerImpl(parent) {}

void FileUnzipWorkerZip7Impl::DoUnzip() {
  total_bytes_ = 0;
  bytes_completed_ = 0;
  is_done_ = false;

  std::string src_archive(req_.src_path.toStdString());
  std::string dst_dir(req_.dst_dir.toStdString());

#if 1
  ZIP7_WRAPPER::Zip7Lister lister;
  if (lister.ListArchive(src_archive)) {
    total_bytes_ = lister.GetArchiveSize();
  }
#endif

  ZIP7_WRAPPER::Zip7Extractor extractor;
  is_extract_success_ = extractor.ExtractArchive(src_archive, dst_dir, this);
}

void FileUnzipWorkerZip7Impl::OnStartWithTotal(const std::string& archive_path, uint64_t total_bytes) {
  LOG_INFO() << archive_path << " total bytes: " << total_bytes;
  total_bytes_ = total_bytes;
  bytes_completed_ = 0;

  if (total_bytes <= 0) {
    LOG_ERROR() << archive_path << " total bytes zero";
    return;
  }
  UnzipResp resp;
  resp.status = UnzipResp::kProgress;
  resp.process_bytes = 0;
  resp.total_bytes = total_bytes_;
  resp.percent = bytes_completed_ * 100.0 / total_bytes_;
  emit UnzipProgress(resp);
}
void FileUnzipWorkerZip7Impl::OnProgress(const std::string& archive_path, uint64_t bytes_completed,
                                         uint64_t total_bytes) {
  bytes_completed_ = bytes_completed;
  total_bytes_ = total_bytes;
  //

  if (total_bytes_ <= 0) {
    LOG_ERROR() << archive_path << " total bytes zero";
    return;
  }
  UnzipResp resp;
  resp.status = UnzipResp::kProgress;
  resp.process_bytes = bytes_completed_;
  resp.total_bytes = total_bytes_;
  resp.percent = bytes_completed_ * 100.0 / total_bytes_;
  emit UnzipProgress(resp);
}
void FileUnzipWorkerZip7Impl::OnDone(const std::string& archive_path) {
  LOG_INFO() << archive_path << " done";
  is_done_ = true;
}
void FileUnzipWorkerZip7Impl::OnFileDone(const std::string& archive_path, const std::string& file_path,
                                         uint64_t bytes_completed) {
  LOG_TRACE() << archive_path << " " << file_path << " done, bytes_completed: " << bytes_completed;
}
bool FileUnzipWorkerZip7Impl::OnCheckBreak() {
  if (NeedExit()) {
    return true;
  }
  return false;
}
