#pragma once

// std
#include <vector>

// qt
#include <QObject>
#include <QString>
#include <QThread>

class FileCategoryWorker : public QThread {
  Q_OBJECT

 public:
  explicit FileCategoryWorker(QObject* parent = nullptr);
  ~FileCategoryWorker() override;

 signals:
  void FileCategoryFinished();
  void FileCategoryCanncelled();

  // tag for progress name
  void FileCategoryBegin(const QString& tag);
  void FileCategoryProgress(int curr_file_index, int total_file_count, const QString& tag);
  void FileCategoryEnd(const QString& tag);

 public:
  void StartMove(const QString& src_dir, const QString& dst_dir);
  void StopMove();

 protected:
  void run() override;

 private:
  void DoMove();
  void GenerateFileIndexInfo(const QString& src_dir, const QString& dst_dir);
  void CollectFileListFromIndexFile(const QString& src_dir, const QStringList& index_list,
                                    QStringList& collected_list);  // NOLINT
  void MoveFilesFromSrcDirToDstDir(const QString& src_dir, const QString& dst_dir, const QString& tag);
  void TraverseDirAndCollectFileList(const QString& dir, QStringList& collected_list);  // NOLINT

 private slots:
  void OnFinished();

 private:
  QString src_dir_;
  QString dst_dir_;
  bool exit_{false};
};
