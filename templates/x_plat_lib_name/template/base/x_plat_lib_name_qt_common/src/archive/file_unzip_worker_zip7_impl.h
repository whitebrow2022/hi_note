#pragma once

#include "file_unzip_worker_impl.h"

// std
#include <vector>

// qt
#include <QObject>
#include <QString>
#include <QThread>

// zip7
#include "zip7_wrapper/zip7_progress_callback.h"

class FileUnzipWorkerZip7Impl : public FileUnzipWorkerImpl, public ZIP7_WRAPPER::Zip7ProgressCallback {
  Q_OBJECT

 public:
  static void Init();
  static void UnInit();

 public:
  explicit FileUnzipWorkerZip7Impl(QObject* parent = nullptr);

 protected:
  void DoUnzip() override;

 protected:
  // 7zpp
  void OnStartWithTotal(const std::string& archive_path, uint64_t total_bytes) override;
  void OnProgress(const std::string& archive_path, uint64_t bytes_completed, uint64_t total_bytes) override;
  void OnDone(const std::string& archive_path) override;
  void OnFileDone(const std::string& archive_path, const std::string& file_path, uint64_t bytes_completed) override;
  bool OnCheckBreak() override;
};
