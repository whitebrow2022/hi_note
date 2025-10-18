#include "file_unzip_worker_impl.h"

// qt
#include <QFileInfo>

// base
#include "x_plat_lib_name_base/log/logger.h"

//
#if defined(WIN32)
#if defined(USE_7ZPP)
#include "file_unzip_worker_7zpp_impl.h"
#endif
#endif
#include "file_unzip_worker_zip7_impl.h"

void FileUnzipWorkerImpl::Init() { FileUnzipWorkerZip7Impl::Init(); }
void FileUnzipWorkerImpl::UnInit() { FileUnzipWorkerZip7Impl::UnInit(); }

FileUnzipWorkerImpl* FileUnzipWorkerImpl::MakeUnzipWorker(QObject* parent) {
#if 1
  return new FileUnzipWorkerZip7Impl(parent);
#else
#if defined(WIN32)
  return new FileUnzipWorker7zppImpl(parent);
#else
  return nullptr;
#endif
#endif
}

FileUnzipWorkerImpl::FileUnzipWorkerImpl(QObject* parent) : QThread(parent) {
  connect(this, &QThread::finished, this, &FileUnzipWorkerImpl::OnFinished, Qt::QueuedConnection);
}

FileUnzipWorkerImpl::~FileUnzipWorkerImpl() {}

bool FileUnzipWorkerImpl::StartUnzip(const UnzipReq& req) {
  req_ = req;

  if (isRunning()) {
    return false;
  }

  exit_ = false;

  LOG_INFO() << " start unzip thread";
  start();
  return true;
}
void FileUnzipWorkerImpl::StopUnzip() {
  if (!isRunning()) {
    return;
  }

  exit_ = true;
  LOG_INFO() << " stop unzip thread";
}

bool FileUnzipWorkerImpl::NeedExit() const { return exit_; }

void FileUnzipWorkerImpl::run() {
  LOG_TRACE() << "";
  DoUnzip();
}

void FileUnzipWorkerImpl::OnFinished() {
  UnzipResp resp;
  resp.process_bytes = bytes_completed_;
  resp.total_bytes = total_bytes_;
  resp.percent = bytes_completed_ * 100.0 / total_bytes_;

  if (exit_) {
    resp.status = UnzipResp::kCancelled;
  } else if (is_done_ && is_extract_success_) {
    resp.status = UnzipResp::kSuccess;
  } else {
    resp.status = UnzipResp::kFailed;
  }

  emit UnzipProgress(resp);
}
