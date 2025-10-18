#include "x_plat_lib_name_qt_common/archive/process_7z_worker.h"

#pragma region QtHeaders
#include <QCoreApplication>
#include <QDir>
#include <QFile>
#include <QFileInfo>
#pragma endregion

#include "file_unzip_worker_impl.h"
#include "x_plat_lib_name_base/log/logger.h"

BEGIN_NAMESPACE_X_PLAT_LIB_NAME_QT_COMMON

void Process7zWorker::Init() { FileUnzipWorkerImpl::Init(); }
void Process7zWorker::UnInit() { FileUnzipWorkerImpl::UnInit(); }

Process7zWorker::Process7zWorker(QObject* parent) : QObject(parent) {}
Process7zWorker::~Process7zWorker() {
  if (unzip_worker_) {
    unzip_worker_->deleteLater();
  }
}

bool Process7zWorker::Start(const QString& src_path, const QString& dst_dir) {
  if (!IsUnzipByProcess()) {
    return StartUnzipWorker(src_path, dst_dir);
  }

#if defined(Q_OS_MACOS)
  QString zip_tool_exe_path = QCoreApplication::applicationDirPath() + "/../Frameworks/7z_console.app";
  if (!QFileInfo(zip_tool_exe_path).isDir()) {
    emit UnzipError(-1, "7z tool not exist");
    return false;
  }
#else
  QString zip_tool_exe_path = QCoreApplication::applicationDirPath() + "/7z.exe";
  QString zip_tool_dll_path = QCoreApplication::applicationDirPath() + "/7z.dll";
  if (!QFileInfo(zip_tool_exe_path).isFile() || !QFileInfo(zip_tool_dll_path).isFile()) {
    emit UnzipError(-1, "7z tool not exist");
    return false;
  }
#endif
  QFileInfo src_zip_info(src_path);
  if (!src_zip_info.isFile()) {
    emit UnzipError(-1, QString("unzip src zip path not exist: %1").arg(src_path));
    return false;
  }
  src_path_ = QDir::toNativeSeparators(src_path);
  dst_dir_ = QDir::toNativeSeparators(dst_dir);

  if (nullptr == process_) {
    process_ = new QProcess(this);
    connect(process_, &QProcess::started, this, [this]() { LOG_INFO() << "7z.exe process started"; });
    connect(process_, &QProcess::readyReadStandardOutput, this, &Process7zWorker::OnProcessOutput);
    connect(process_, &QProcess::readyReadStandardError, this, &Process7zWorker::OnProcessError);
    connect(process_, static_cast<void (QProcess::*)(int, QProcess::ExitStatus)>(&QProcess::finished), this,
            &Process7zWorker::OnProcessFinished);
    connect(process_, &QProcess::errorOccurred, this, [this](QProcess::ProcessError err) {
      LOG_ERROR() << "unzip " << src_path_.toStdString() << " => " << dst_dir_.toStdString() << " failed: " << err;
    });
  }

  QStringList args;
  args.append("x");
  args.append(src_path_);
  args.append("-o" + dst_dir_);
  args.append("-aoa");
  args.append("-bsp1");
  process_->start(zip_tool_exe_path, args);
  if (!process_->waitForStarted()) {
    QString errMsg("7z.exe process not started");
    LOG_ERROR() << errMsg.toStdString();
    emit UnzipError(-1, errMsg);
    return false;
  }

  LOG_TRACE() << "unzip started: " << src_path_.toStdString() << " => " << dst_dir_.toStdString();
  return true;
}
void Process7zWorker::Stop() {
  LOG_TRACE() << "unzip stop: " << src_path_.toStdString() << " => " << dst_dir_.toStdString();
  if (!IsUnzipByProcess()) {
    StopUnzipWorker();
    return;
  }
  if (process_) {
    process_->kill();
    process_->waitForFinished(1);
    process_->deleteLater();
    process_ = nullptr;
  }
}

bool Process7zWorker::StartUnzipWorker(const QString& src_path, const QString& dst_dir) {
  src_zip_file_total_size_ = 0;

#if defined(WIN32)
  QString zip_tool_dll_path = QCoreApplication::applicationDirPath() + "/7z.dll";
  if (!QFileInfo(zip_tool_dll_path).isFile()) {
    emit UnzipError(-1, "7z dll not exist");
    return false;
  }
#else
  QString zip_tool_dll_path = QCoreApplication::applicationDirPath() + "/../FrameWorks/Format7zF.framework";
  if (!QFileInfo(zip_tool_dll_path).isDir()) {
    emit UnzipError(-1, "Format7zF framework not exist");
    return false;
  }
#endif

  QFileInfo src_zip_info(src_path);
  if (!src_zip_info.isFile()) {
    emit UnzipError(-1, QString("unzip src zip path not exist: %1").arg(src_path));
    return false;
  }

  src_path_ = QDir::toNativeSeparators(src_path);
  dst_dir_ = QDir::toNativeSeparators(dst_dir);

  if (nullptr == unzip_worker_) {
    unzip_worker_ = FileUnzipWorkerImpl::MakeUnzipWorker();
    connect(
        unzip_worker_, &FileUnzipWorkerImpl::UnzipProgress, this,
        [this](const UnzipResp& resp) {
          UnzipResp::Status status = resp.status;
          if (status == UnzipResp::kProgress) {
            src_zip_file_total_size_ = resp.total_bytes;
            emit UnzipProgress(resp.percent, resp.process_bytes);
          } else if (status == UnzipResp::kSuccess) {
            emit UnzipFinished(0);
          } else if (status == UnzipResp::kFailed) {
            emit UnzipError(-1, "7zpp unzip error");
            emit UnzipFinished(-1);
          } else if (status == UnzipResp::kCancelled) {
            emit UnzipFinished(-1);
          }
        },
        Qt::QueuedConnection);
  }

  if (!unzip_worker_) {
    return false;
  }
  UnzipReq req;
  req.src_path = src_path_;
  req.dst_dir = dst_dir_;
  unzip_worker_->StartUnzip(req);
  return false;
}
void Process7zWorker::StopUnzipWorker() {
  if (unzip_worker_) {
    unzip_worker_->StopUnzip();
  }
}

bool Process7zWorker::IsUnzipByProcess() const { return true; }

void Process7zWorker::OnProcessFinished(int exit_code, QProcess::ExitStatus exit_status) {
  LOG_INFO() << "7z.exe process finished, result exit code: " << exit_code << ", exitStatus: " << exit_status;

  if (0 == exit_code) {
    emit UnzipProgress(100, src_zip_file_total_size_);
  }

  emit UnzipFinished(exit_code);
}
void Process7zWorker::OnProcessOutput() {
  if (!process_) {
    return;
  }
  QString msg = process_->readAllStandardOutput();
  int index_percent = msg.indexOf("%");
  int percent = 0;

  if (index_percent != -1) {
    QString sub_string = msg.mid(index_percent - 3, 3).trimmed();
    percent = sub_string.toInt();
    emit UnzipProgress(percent, (src_zip_file_total_size_ * percent) / 100);
  }
}
void Process7zWorker::OnProcessError() {
  QString msg = QString::fromLocal8Bit(process_->readAllStandardError()).trimmed();
  emit UnzipError(-1, msg);
}

END_NAMESPACE_X_PLAT_LIB_NAME_QT_COMMON
