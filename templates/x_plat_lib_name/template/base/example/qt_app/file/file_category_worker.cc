#include "file_category_worker.h"

// qt
#include <QCryptographicHash>
#include <QDebug>
#include <QDir>
#include <QFileInfo>
#include <QJsonArray>
#include <QJsonObject>
#include <QJsonParseError>
#include <QMap>
#include <QProcess>
#include <QRegularExpression>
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

QString GetIndexFilePath(const QString& dst_dir) {
  QString index_file_path = dst_dir + "/" + "file_category_launcher";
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

namespace {
struct FileVersionInfo {
  QString remoteName;
  QString md5;
  int64_t fileSize{0};

  QT_AUTO_SAFE_JSON_CONVERTER(FileVersionInfo, remoteName, md5, fileSize);
};
QString GetVersionFilePath(const QString& dst_dir) {
  QString index_file_path = dst_dir + "/" + "pkg_version";
  return index_file_path;
}
}  // namespace

FileCategoryWorker::FileCategoryWorker(QObject* parent) : QThread(parent) {
  connect(this, &QThread::finished, this, &FileCategoryWorker::OnFinished, Qt::QueuedConnection);
}
FileCategoryWorker::~FileCategoryWorker() {}

void FileCategoryWorker::StartMove(const QString& src_dir, const QString& dst_dir) {
  if (isRunning()) {
    return;
  }

  exit_ = false;
  src_dir_ = src_dir;
  dst_dir_ = dst_dir;
  LOG_INFO() << " start move resource thread";
  start();
}
void FileCategoryWorker::StopMove() {
  if (!isRunning()) {
    emit FileCategoryCanncelled();
    return;
  }
  // kill thread
  exit_ = true;
  LOG_INFO() << " stop move resource thread";
}

void FileCategoryWorker::run() {
  LOG_TRACE() << "";
  DoMove();
}

void FileCategoryWorker::DoMove() {
  QString src_dir = src_dir_;
  QString dst_dir = dst_dir_;
  GenerateFileIndexInfo(src_dir, dst_dir);
}
void FileCategoryWorker::GenerateFileIndexInfo(const QString& src_dir, const QString& dst_dir) {
  QStringList file_list;
  TraverseDirAndCollectFileList(src_dir, file_list);
  const QString video_file_dir = src_dir + "/" + "ZenlessZoneZero_Data/StreamingAssets/Video/HD";
  QString index_file_path = GetIndexFilePath(dst_dir);
  QFile index_file(index_file_path);
  if (!index_file.open(QIODevice::WriteOnly | QIODevice::Text)) {
    return;
  }
  QString version_file_path = GetVersionFilePath(dst_dir);
  QFile version_file(version_file_path);
  if (!version_file.open(QIODevice::WriteOnly | QIODevice::Text)) {
    return;
  }
  emit FileCategoryBegin("");
  QTextStream index_file_out(&index_file);
  QTextStream version_file_out(&version_file);
  int moved_file_count = 0;
  int total_file_count = file_list.count();
  for (const auto& file_path : file_list) {
    moved_file_count++;
    if (exit_) {
      break;
    }
    QFileInfo file_info(file_path);
    if (!file_info.isFile()) {
      continue;
    }
    QString clean_full_file_path = QDir::cleanPath(file_path);
    QString clean_src_dir = QDir::cleanPath(src_dir);
    QString src_relative_path = QDir(clean_src_dir).relativeFilePath(clean_full_file_path);
    auto src_dir_name_list = src_relative_path.split("/", Qt::SkipEmptyParts);
    if (src_dir_name_list.size() == 1) {
      QString root_file_name = src_dir_name_list.first();
      if (file_info.suffix() != "exe" && file_info.suffix() != "dll") {
        continue;
      }
      // generate version info
      QString file_relative_path = QDir(src_dir).relativeFilePath(file_path);
      QString md5;
      do {
        QFile file(file_path);
        if (!file.open(QIODevice::ReadOnly)) {
          LOG_WARN() << file_path.toStdString() << " open failed";
          break;
        }

        QCryptographicHash hash(QCryptographicHash::Md5);

        while (!file.atEnd()) {
          if (exit_) {
            break;
          }
          QByteArray buffer = file.read(1024 * 1024);
          hash.addData(buffer);
        }
        file.close();

        QByteArray result = hash.result();
        md5 = result.toHex();
      } while (false);
      int64_t file_size = file_info.size();
      FileVersionInfo file_version_info{file_relative_path, md5, file_size};

      X_JSON::Value json_data = file_version_info;
      QString json_str = QSafeJson(json_data).Dump();
      json_str.remove('\n');
      json_str.remove('\r');
      version_file_out << json_str;
      version_file_out << "\n";

      QString dst_file_path = dst_dir + "/" + file_relative_path;
      QFileInfo dst_file_info(dst_file_path);
      if (dst_file_info.isFile()) {
        QFile::remove(dst_file_path);
      }
      QDir dst_file_dir = dst_file_info.absoluteDir();
      if (!dst_file_dir.exists()) {
        if (!dst_file_dir.mkpath(dst_file_dir.path())) {
          LOG_ERROR() << "mkdir failed " << dst_file_dir.path().toStdString();
          continue;
        }
      }
      // move here
      if (QFile::copy(file_path, dst_file_path)) {
      } else {
        LOG_WARN() << "copy " << file_path.toStdString() << " to " << dst_file_path.toStdString();
      }
      continue;
    }
    QString clean_video_file_dir = QDir::cleanPath(video_file_dir);
    if (!clean_full_file_path.contains(clean_video_file_dir)) {
      continue;
    }
    QString category_relative_path = QDir(clean_video_file_dir).relativeFilePath(clean_full_file_path);
    auto dir_name_list = category_relative_path.split("/", Qt::SkipEmptyParts);
    if (dir_name_list.size() < 2) {
      continue;
    }
    QString category_name = dir_name_list.first();
    QString file_relative_path = QDir(src_dir).relativeFilePath(file_path);
    FileDepotInfo file_depot_info{file_relative_path, category_name};

    X_JSON::Value json_data = file_depot_info;
    QString json_str = QSafeJson(json_data).Dump();
    json_str.remove('\n');
    json_str.remove('\r');
    index_file_out << json_str;
    index_file_out << "\n";

    {
      QString dst_file_path = dst_dir + "/" + file_relative_path;
      QFileInfo dst_file_info(dst_file_path);
      if (dst_file_info.isFile()) {
        QFile::remove(dst_file_path);
      }
      QDir dst_file_dir = dst_file_info.absoluteDir();
      if (!dst_file_dir.exists()) {
        if (!dst_file_dir.mkpath(dst_file_dir.path())) {
          LOG_ERROR() << "mkdir failed " << dst_file_dir.path().toStdString();
          continue;
        }
      }
      // move here
      if (QFile::copy(file_path, dst_file_path)) {
      } else {
        LOG_WARN() << "copy " << file_path.toStdString() << " to " << dst_file_path.toStdString();
      }
      emit FileCategoryProgress(moved_file_count, total_file_count, "");
    }
  }
  index_file.close();

  LOG_INFO() << "move files end!";
  if (!exit_) {
    emit FileCategoryEnd("");
  }
}
void FileCategoryWorker::CollectFileListFromIndexFile(const QString& src_dir, const QStringList& index_list,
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
void FileCategoryWorker::MoveFilesFromSrcDirToDstDir(const QString& src_dir, const QString& dst_dir,
                                                     const QString& tag) {
  emit FileCategoryBegin(tag);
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
    emit FileCategoryProgress(moved_file_count, file_list.count(), tag);
    moved_file_count++;
  }
  auto move_end_ts = QDateTime::currentDateTime();
  LOG_INFO() << "move file, count: " << moved_file_count << ", cost: " << move_begin_ts.msecsTo(move_end_ts) << " ms";

  LOG_INFO() << "move files end!";
  if (!exit_) {
    emit FileCategoryEnd(tag);
  }
}

void FileCategoryWorker::TraverseDirAndCollectFileList(const QString& dir_str, QStringList& collected_list) {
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

void FileCategoryWorker::OnFinished() {
  if (!exit_) {
    emit FileCategoryFinished();
  } else {
    emit FileCategoryCanncelled();
  }
}
