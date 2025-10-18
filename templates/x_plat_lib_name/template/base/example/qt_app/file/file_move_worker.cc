#include "file_move_worker.h"

// qt
#include <QDebug>
#include <QDir>
#include <QFileInfo>
#include <QJsonArray>
#include <QJsonObject>
#include <QJsonParseError>
#include <QMap>
#include <QProcess>
#include <QVariant>

// base
#include "x_plat_lib_name_base/json/json.h"
#include "x_plat_lib_name_base/log/logger.h"
#include "x_plat_lib_name_qt_common/common/user_defaults_manager.h"
#include "x_plat_lib_name_qt_common/json/qjson.h"

using X_PLAT_LIB_NAME_QT_COMMON::UserDefaultsManager;

namespace {
constexpr const char kIntervalTime[] = "interval_time_between_move_task";
}  // namespace

namespace {
struct FileDepotInfo {
  QString fileName;
  QString category;

  QT_AUTO_SAFE_JSON_CONVERTER(FileDepotInfo, fileName, category);
};

QString GetIndexFilePath(const QString& src_dir) {
  QString index_file_path = src_dir + "/" + "file_category";
  return index_file_path;
}
int GetIntervalMs() {
  QString interval_time_str = UserDefaultsManager::GetInstance().GetValue(kIntervalTime, "0");
  int interval_time = interval_time_str.toInt();
  if (interval_time < 0) {
    interval_time = 0;
  }
  return interval_time;
}
}  // namespace

FileMoveWorker::FileMoveWorker(QObject* parent) : QThread(parent) {
  connect(this, &QThread::finished, this, &FileMoveWorker::OnFinished, Qt::QueuedConnection);
}
FileMoveWorker::~FileMoveWorker() {}

void FileMoveWorker::StartMove(const QString& src_dir, const QString& dst_dir) {
  if (isRunning()) {
    return;
  }

  exit_ = false;
  src_dir_ = src_dir;
  dst_dir_ = dst_dir;
  LOG_INFO() << " start move resource thread";
  start();
}
void FileMoveWorker::StopMove() {
  if (!isRunning()) {
    emit FileMoveCanncelled();
    return;
  }
  // kill thread
  exit_ = true;
  LOG_INFO() << " stop move resource thread";
}

void FileMoveWorker::run() {
  LOG_TRACE() << "";
  DoMove();
}

void FileMoveWorker::DoMove() {
  QString src_dir = src_dir_;
  QString dst_dir = dst_dir_;
  GenerateFileIndexInfo(src_dir);
  QThread::msleep(100);
  MoveFilesFromSrcDirToDstDir(src_dir, dst_dir, kSrcToDstTag);
  if (!exit_) {
    QThread::msleep(1000);
  }
  MoveFilesFromSrcDirToDstDir(dst_dir, src_dir, kDstToSrcTag);
  if (!exit_) {
    QThread::msleep(1000);
  }
  do {
    if (!QFileInfo(dst_dir).isDir()) {
      break;
    }
    QStringList dst_file_list;
    TraverseDirAndCollectFileList(dst_dir, dst_file_list);
    if (dst_file_list.size() > 0) {
      break;
    }

    auto begin_ts = QDateTime::currentDateTime();
    QDir dir(dst_dir);
    dir.removeRecursively();
    dir.mkpath(dst_dir);
    auto end_ts = QDateTime::currentDateTime();
    LOG_INFO() << "delete '" << dst_dir.toStdString() << "', cost: " << begin_ts.msecsTo(end_ts) << " ms";
  } while (false);
}
void FileMoveWorker::GenerateFileIndexInfo(const QString& src_dir) {
  QStringList file_list;
  TraverseDirAndCollectFileList(src_dir, file_list);
  const QString video_file_dir = src_dir + "/" + "ZenlessZoneZero_Data/StreamingAssets/Video/HD";
  QString index_file_path = GetIndexFilePath(src_dir);
  QFile index_file(index_file_path);
  if (!index_file.open(QIODevice::WriteOnly | QIODevice::Text)) {
    return;
  }
  QTextStream index_file_out(&index_file);
  for (const auto& file_path : file_list) {
    if (exit_) {
      break;
    }
    if (!QDir::cleanPath(file_path).contains(QDir::cleanPath(video_file_dir))) {
      continue;
    }
    QString file_relative_path = QDir(src_dir).relativeFilePath(file_path);
    FileDepotInfo file_depot_info{file_relative_path, "video"};

    X_JSON::Value json_data = file_depot_info;
    QString json_str = QSafeJson(json_data).Dump();
    json_str.remove('\n');
    json_str.remove('\r');
    index_file_out << json_str;
    index_file_out << "\n";
  }
  index_file.close();
}
void FileMoveWorker::CollectFileListFromIndexFile(const QString& src_dir, const QStringList& index_list,
                                                  QStringList& collected_list) {
  QString index_file_path = GetIndexFilePath(src_dir);
  auto begin_ts = QDateTime::currentDateTime();
  QFile index_file(index_file_path);
  if (!index_file.open(QIODevice::ReadOnly | QIODevice::Text)) {
    LOG_ERROR() << "read " << index_file_path.toStdString() << " failed";
  } else {
    QTextStream in(&index_file);
    while (!in.atEnd()) {
      QString line = in.readLine();
      FileDepotInfo file_depot_info;
      auto json_data = QSafeJson::Parse(line);
      json_data.template get_to<FileDepotInfo>(file_depot_info);
      if (index_list.contains(file_depot_info.category)) {
        collected_list.push_back(src_dir + "/" + file_depot_info.fileName);
      }
    }
    index_file.close();
  }
  auto end_ts = QDateTime::currentDateTime();
  LOG_INFO() << "collect file list from index file '" << index_file_path.toStdString()
             << "', cost: " << begin_ts.msecsTo(end_ts) << " ms";
}
void FileMoveWorker::MoveFilesFromSrcDirToDstDir(const QString& src_dir, const QString& dst_dir, const QString& tag) {
  emit FileMoveBegin(tag);
  if (exit_) {
    return;
  }
  LOG_INFO() << "move files begin: from '" << src_dir.toStdString() << "' to '" << dst_dir.toStdString() << "'";
  QStringList file_list;
  auto begin_ts = QDateTime::currentDateTime();
  QString index_file_path = GetIndexFilePath(src_dir);
  bool is_index_file_valid = false;
  if (!is_index_file_valid) {
    is_index_file_valid = QFileInfo(index_file_path).isFile();
  }
  if (is_index_file_valid) {
    QStringList index_list;
    index_list << "video";
    index_list << "video1";
    CollectFileListFromIndexFile(src_dir, index_list, file_list);
    QFile::remove(index_file_path);
  } else {
    TraverseDirAndCollectFileList(src_dir, file_list);
  }
  auto collect_end_ts = QDateTime::currentDateTime();
  LOG_INFO() << "collect file list, cost: " << begin_ts.msecsTo(collect_end_ts) << " ms";

  auto move_begin_ts = QDateTime::currentDateTime();
  int moved_file_count = 0;
  for (const auto& file_path : file_list) {
    if (exit_) {
      break;
    }

    QFileInfo file_info(file_path);
    if (!file_info.isFile()) {
      continue;
    }

    QString file_relative_path = QDir(src_dir).relativeFilePath(file_path);
    QString dst_file_path = dst_dir + "/" + file_relative_path;
    QFileInfo dst_file_info(dst_file_path);
    if (dst_file_info.isFile()) {
      continue;
    }
    QDir dst_file_dir = dst_file_info.absoluteDir();
    if (!dst_file_dir.exists()) {
      if (!dst_file_dir.mkpath(dst_file_dir.path())) {
        continue;
      }
    }
    // move here
    QFile src_file(file_path);
    if (src_file.rename(dst_file_path)) {
    } else {
      LOG_WARN() << "rename " << file_path.toStdString() << " to " << dst_file_path.toStdString();
    }

    int ms = GetIntervalMs();
    if (ms > 0) {
      QThread::msleep(ms);
    }
    emit FileMoveProgress(moved_file_count, file_list.count(), tag);
    moved_file_count++;
  }
  auto move_end_ts = QDateTime::currentDateTime();
  LOG_INFO() << "move file, count: " << moved_file_count << ", cost: " << move_begin_ts.msecsTo(move_end_ts) << " ms";

  LOG_INFO() << "move files end!";
  if (!exit_) {
    emit FileMoveEnd(tag);
  }
}

void FileMoveWorker::TraverseDirAndCollectFileList(const QString& dir_str, QStringList& collected_list) {
  QDir dir(dir_str);
  if (!dir.exists()) {
    return;
  }
  QFileInfoList list = dir.entryInfoList(QDir::Dirs | QDir::NoDotAndDotDot);
  for (const QFileInfo& info : list) {
    TraverseDirAndCollectFileList(info.absoluteFilePath(), collected_list);
  }
  QFileInfoList file_info_list = dir.entryInfoList(QDir::Files);
  for (const QFileInfo& file_info : file_info_list) {
    collected_list.push_back(file_info.absoluteFilePath());
  }
}

void FileMoveWorker::OnFinished() {
  if (!exit_) {
    emit FileMoveFinished();
  } else {
    emit FileMoveCanncelled();
  }
}
