#pragma once

// std
#include <vector>

// qt
#include <QObject>
#include <QString>
#include <QThread>

struct UnzipReq {
  QString src_path;
  QString dst_dir;
};
struct UnzipResp {
  enum Status {
    kUnknown,
    kSuccess,
    kFailed,
    kProgress,
    kCancelled,
  };

  Status status{UnzipResp::kUnknown};
  int percent{0};
  qint64 process_bytes{0};
  qint64 total_bytes{0};
};
Q_DECLARE_METATYPE(UnzipResp);

class FileUnzipWorkerImpl : public QThread {
  Q_OBJECT

 public:
  static void Init();
  static void UnInit();

 public:
  static FileUnzipWorkerImpl* MakeUnzipWorker(QObject* parent = nullptr);

 public:
  explicit FileUnzipWorkerImpl(QObject* parent = nullptr);
  ~FileUnzipWorkerImpl() override;

 public:
  bool StartUnzip(const UnzipReq& req);
  void StopUnzip();

 signals:
  void UnzipProgress(const UnzipResp& resp);

 protected:
  virtual void DoUnzip() = 0;
  bool NeedExit() const;

 protected:
  void run() override;

 private slots:
  void OnFinished();

 private:
  bool exit_{false};

 protected:
  UnzipReq req_;
  qint64 total_bytes_{0};
  qint64 bytes_completed_{0};
  bool is_done_{false};

  bool is_extract_success_{false};
};
