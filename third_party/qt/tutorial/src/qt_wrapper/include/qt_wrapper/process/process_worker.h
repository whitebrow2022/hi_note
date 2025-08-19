#pragma once

#include <QObject>
#include <QProcess>
#include <QStringList>

#include "qt_wrapper/qt_wrapper_export.h"

BEGIN_NAMESPACE_QT_WRAPPER

class QT_WRAPPER_API ProcessWorker : public QObject {
  Q_OBJECT

 public:
  explicit ProcessWorker(bool auto_destory = false);
  ~ProcessWorker() override;

  void Run(const QString& process_path, const QStringList& args);

 private:
  void OnWorkerFinished();

 private slots:
  void OnProcessStarted();
  void OnProcessFinished(int exitCode, ::QProcess::ExitStatus exitStatus);
  void OnProcessErrorOccurred(::QProcess::ProcessError error);
  void OnProcessStateChanged(::QProcess::ProcessState state);
  void OnProcessReadyReadStandardOutput();
  void OnProcessReadyReadStandardError();

 private:
  QProcess* process_{nullptr};
  bool auto_destory_{false};

 private:
  quint64 id_{0};
  static quint64 s_id_;
};

END_NAMESPACE_QT_WRAPPER
