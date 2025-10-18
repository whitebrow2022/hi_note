#pragma once

#include "file_unzip_worker_impl.h"

// std
#include <vector>

// qt
#include <QObject>
#include <QString>
#include <QThread>

#if defined(WIN32)

// 7zpp
#pragma warning(push)
#pragma warning(disable : 4100)
#include "7zpp/7zpp.h"
#pragma warning(pop)

class FileUnzipWorker7zppImpl : public FileUnzipWorkerImpl, public SevenZip::ProgressCallback {
  Q_OBJECT

 public:
  explicit FileUnzipWorker7zppImpl(QObject* parent = nullptr);

 protected:
  void DoUnzip() override;

 protected:
  // 7zpp
  void OnStartWithTotal(const SevenZip::TString& archive_path, unsigned __int64 total_bytes) override;
  void OnProgress(const SevenZip::TString& archive_path, unsigned __int64 bytes_completed) override;
  void OnDone(const SevenZip::TString& archive_path) override;
  void OnFileDone(const SevenZip::TString& archive_path, const SevenZip::TString& file_path,
                  unsigned __int64 bytes_completed) override;
  bool OnCheckBreak() override;
};

#endif
