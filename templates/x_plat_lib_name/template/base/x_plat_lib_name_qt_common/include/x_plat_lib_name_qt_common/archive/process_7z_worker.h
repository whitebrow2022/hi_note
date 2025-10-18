#pragma once

#include "x_plat_lib_name_qt_common/x_plat_lib_name_qt_common_export.h"

// qt headers
#include <QObject>
#include <QString>

//
#include "x_plat_lib_name_qt_common/io/x_process.h"

class FileUnzipWorkerImpl;

BEGIN_NAMESPACE_X_PLAT_LIB_NAME_QT_COMMON

class X_PLAT_LIB_NAME_QT_COMMON_API Process7zWorker : public QObject {
  Q_OBJECT

 public:
  static void Init();
  static void UnInit();

 public:
  explicit Process7zWorker(QObject* parent = nullptr);
  ~Process7zWorker() override;

 public:
  bool Start(const QString& src_path, const QString& dst_dir);
  void Stop();

 signals:
  void UnzipProgress(int percent, qint64 process_bytes);
  void UnzipFinished(int exit_code);
  void UnzipError(int error_code, const QString& err_msg);

 private:
  bool StartUnzipWorker(const QString& src_path, const QString& dst_dir);
  void StopUnzipWorker();

  bool IsUnzipByProcess() const;

 private slots:
  void OnProcessFinished(int exit_code, QProcess::ExitStatus exit_status);
  void OnProcessOutput();
  void OnProcessError();

 private:
  QString src_path_;
  QString dst_dir_;
  qint64 src_zip_file_total_size_{0};

  QProcess* process_{nullptr};
  FileUnzipWorkerImpl* unzip_worker_{nullptr};
};

END_NAMESPACE_X_PLAT_LIB_NAME_QT_COMMON
