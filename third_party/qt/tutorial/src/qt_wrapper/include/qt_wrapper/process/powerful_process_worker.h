#pragma once

#include "qt_wrapper/qt_wrapper_export.h"

//
#include <QObject>
#include <QStringList>

//
#include "qt_wrapper/process/q_process.h"

BEGIN_NAMESPACE_QT_WRAPPER

class QT_WRAPPER_API PowerfulProcessWorker : public QObject {
  Q_OBJECT

 public:
  explicit PowerfulProcessWorker(bool auto_destory = false);
  ~PowerfulProcessWorker() override;

  void Run(const QString& process_path, const QStringList& args);

 private:
  void OnWorkerFinished();

 private slots:
  void OnProcessStarted();
  void OnProcessFinished(int exitCode, QT_WRAPPER::QProcess::ExitStatus exitStatus);
  void OnProcessErrorOccurred(QT_WRAPPER::QProcess::ProcessError error);
  void OnProcessStateChanged(QT_WRAPPER::QProcess::ProcessState state);
  void OnProcessReadyReadStandardOutput();
  void OnProcessReadyReadStandardError();

 private:
  QT_WRAPPER::QProcess* process_{nullptr};
  bool auto_destory_{false};

 private:
  quint64 id_{0};
  static quint64 s_id_;
};

END_NAMESPACE_QT_WRAPPER
