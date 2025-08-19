#include "qt_wrapper/process/powerful_process_worker.h"

//
#include "spdlog_wrapper/log/logger.h"

BEGIN_NAMESPACE_QT_WRAPPER

quint64 PowerfulProcessWorker::s_id_ = 0;

PowerfulProcessWorker::PowerfulProcessWorker(bool auto_destory) : auto_destory_(auto_destory) {
  id_ = s_id_++;
  LOG_TRACE() << "inst id: " << id_;
}
PowerfulProcessWorker::~PowerfulProcessWorker() { LOG_TRACE() << "inst id: " << id_; }

void PowerfulProcessWorker::Run(const QString& process_path, const QStringList& args) {
  if (process_) {
    LOG_WARN() << "have running process id: " << process_->processId();

    process_->kill();
    process_->deleteLater();
    process_ = nullptr;
  }

  process_ = new QProcess();
  connect(process_, &QProcess::started, this, &PowerfulProcessWorker::OnProcessStarted);
  connect(process_, static_cast<void (QProcess::*)(int, QProcess::ExitStatus)>(&QProcess::finished), this,
          &PowerfulProcessWorker::OnProcessFinished, Qt::QueuedConnection);
  connect(process_, &QProcess::errorOccurred, this, &PowerfulProcessWorker::OnProcessErrorOccurred,
          Qt::QueuedConnection);
  connect(process_, &QProcess::stateChanged, this, &PowerfulProcessWorker::OnProcessStateChanged);
  connect(process_, &QProcess::readyReadStandardOutput, this, &PowerfulProcessWorker::OnProcessReadyReadStandardOutput,
          Qt::QueuedConnection);
  connect(process_, &QProcess::readAllStandardError, this, &PowerfulProcessWorker::OnProcessReadyReadStandardError,
          Qt::QueuedConnection);

  process_->start(process_path, args);
  if (!process_->waitForStarted()) {
    LOG_ERROR() << process_path.toStdString() << " not started";
    OnWorkerFinished();
  }
}

void PowerfulProcessWorker::OnWorkerFinished() {
  LOG_TRACE() << "";
  if (process_) {
    process_->deleteLater();
    process_ = nullptr;
  }
  if (auto_destory_) {
    deleteLater();
  }
}

void PowerfulProcessWorker::OnProcessStarted() { LOG_TRACE() << ""; }
void PowerfulProcessWorker::OnProcessFinished(int exit_code, QProcess::ExitStatus exit_status) {
  LOG_TRACE() << "exit_code: " << exit_code << ", exit_status: " << exit_status;
  OnWorkerFinished();
}
void PowerfulProcessWorker::OnProcessErrorOccurred(QProcess::ProcessError error) { LOG_TRACE() << "error: " << error; }
void PowerfulProcessWorker::OnProcessStateChanged(QProcess::ProcessState state) { LOG_TRACE() << "state: " << state; }
void PowerfulProcessWorker::OnProcessReadyReadStandardOutput() {
  LOG_TRACE() << "";
  QString msg = process_->readAllStandardOutput();
  LOG_INFO() << "msg: " << msg.toStdString();
}
void PowerfulProcessWorker::OnProcessReadyReadStandardError() {
  LOG_TRACE() << "";
  QString msg = process_->readAllStandardError();
  LOG_ERROR() << "error: " << msg.toStdString();
}

END_NAMESPACE_QT_WRAPPER
