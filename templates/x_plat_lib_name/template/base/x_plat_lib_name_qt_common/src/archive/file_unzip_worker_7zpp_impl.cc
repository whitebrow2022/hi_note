#include "file_unzip_worker_7zpp_impl.h"

// qt
#include <QFileInfo>

// base
#include "x_plat_lib_name_base/log/logger.h"

#if defined(WIN32)

FileUnzipWorker7zppImpl::FileUnzipWorker7zppImpl(QObject* parent) : FileUnzipWorkerImpl(parent) {}

void FileUnzipWorker7zppImpl::DoUnzip() {
  total_bytes_ = 0;
  bytes_completed_ = 0;
  is_done_ = false;

  SevenZip::SevenZipLibrary zip_lib;
  auto ret = zip_lib.Load(SevenZip::TString(L"7z.dll"));
  if (!ret) {
    return;
  }

  SevenZip::TString src_archive(req_.src_path.toStdWString());
  SevenZip::TString dst_dir(req_.dst_dir.toStdWString());

  SevenZip::SevenZipExtractor extractor(zip_lib, src_archive);
  if (!extractor.DetectCompressionFormat()) {
    extractor.SetCompressionFormat(SevenZip::CompressionFormat::Unknown);
  }
  LOG_INFO() << " get " << req_.src_path.toStdString() << " items begin...";
  auto items_names = extractor.GetItemsNames();
  LOG_INFO() << " get " << req_.src_path.toStdString() << " items end";
  if (items_names.size() > 0) {
    LOG_INFO() << " remove " << items_names.size() << " existing files begin...";
    for (const auto& item_name : items_names) {
      // remove same name file
      QString full_file_path = QString("%1\\%2").arg(dst_dir).arg(QString::fromStdWString(item_name));
      QFileInfo fileInfo(full_file_path);
      if (fileInfo.isFile()) {
        QFile::setPermissions(full_file_path, QFileDevice::ReadOther | QFileDevice::WriteOther);
        QFile file(full_file_path);
        if (!file.remove()) {
          LOG_ERROR() << " remove file failed: " << full_file_path.toStdString();
        }
      }
    }

    LOG_INFO() << " remove " << items_names.size() << " existing files end";
  }

  is_extract_success_ = extractor.ExtractArchive(dst_dir, this);
}

void FileUnzipWorker7zppImpl::OnStartWithTotal(const SevenZip::TString& archive_path, unsigned __int64 total_bytes) {
  LOG_INFO() << QString::fromStdWString(archive_path).toStdString() << " total bytes: " << total_bytes;
  total_bytes_ = total_bytes;
  bytes_completed_ = 0;

  if (total_bytes <= 0) {
    LOG_ERROR() << QString::fromStdWString(archive_path).toStdString() << " total bytes zero";
    return;
  }
  UnzipResp resp;
  resp.status = UnzipResp::kProgress;
  resp.process_bytes = 0;
  resp.total_bytes = total_bytes_;
  resp.percent = bytes_completed_ * 100.0 / total_bytes_;
  emit UnzipProgress(resp);
}
void FileUnzipWorker7zppImpl::OnProgress(const SevenZip::TString& archive_path, unsigned __int64 bytes_completed) {
  bytes_completed_ += bytes_completed;
  //

  if (total_bytes_ <= 0) {
    LOG_ERROR() << QString::fromStdWString(archive_path).toStdString() << " total bytes zero";
    return;
  }
  UnzipResp resp;
  resp.status = UnzipResp::kProgress;
  resp.process_bytes = bytes_completed_;
  resp.total_bytes = total_bytes_;
  resp.percent = bytes_completed_ * 100.0 / total_bytes_;
  emit UnzipProgress(resp);
}
void FileUnzipWorker7zppImpl::OnDone(const SevenZip::TString& archive_path) {
  LOG_INFO() << QString::fromStdWString(archive_path).toStdString() << " done";
  is_done_ = true;
}
void FileUnzipWorker7zppImpl::OnFileDone(const SevenZip::TString& archive_path, const SevenZip::TString& file_path,
                                         unsigned __int64 bytes_completed) {
  LOG_TRACE() << QString::fromStdWString(archive_path).toStdString() << " "
              << QString::fromStdWString(file_path).toStdString() << " done, bytes_completed: " << bytes_completed;
}
bool FileUnzipWorker7zppImpl::OnCheckBreak() {
  if (NeedExit()) {
    return true;
  }
  return false;
}

#endif
