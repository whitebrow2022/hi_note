#include "x_plat_lib_name_qt_common/common/user_defaults_manager.h"

// stl headers
#include <map>

// qt headers
#include <QDir>
#include <QFile>
#include <QStandardPaths>
#include <QTextStream>

// base
#include "x_plat_lib_name_base/json/json.h"

BEGIN_NAMESPACE_X_PLAT_LIB_NAME_QT_COMMON

namespace {
constexpr const char kAppConfigFileName[] = "user_defaults.json";

struct CacheInfo {
  // TODO(knief): why json.template get_to<CacheInfo>(cache_info) not worked if use std::map<QString, QString>
  std::map<std::string, std::string> common_info;

  AUTO_SAFE_JSON_CONVERTER(CacheInfo, common_info);
};

CacheInfo cache_info;

inline QString GetAppDataFullPath() {
  QString app_data_dir_str = QStandardPaths::writableLocation(QStandardPaths::AppDataLocation);
  return app_data_dir_str;
}
inline QString GetAppCacheFullPath() {
  QString db_path = QString("%1/%3").arg(GetAppDataFullPath()).arg(kAppConfigFileName);
  return db_path;
}

}  // namespace

UserDefaultsManager& UserDefaultsManager::GetInstance() {
  static UserDefaultsManager instance;
  return instance;
}

QString UserDefaultsManager::GetValue(const QString& qtKey, const QString& defaultValue) const {
  static bool first_get_value = true;
  if (first_get_value) {
    LoadCacheInfo();
    first_get_value = false;
  }
  std::string key = qtKey.toStdString();
  auto it = cache_info.common_info.find(key);
  if (it == cache_info.common_info.end()) {
    return defaultValue;
  }
  return QString::fromStdString(it->second);
}
void UserDefaultsManager::SetValue(const QString& qtKey, const QString& qtValue) {
  std::string key = qtKey.toStdString();
  std::string value = qtValue.toStdString();
  auto it = cache_info.common_info.find(key);
  if (it != cache_info.common_info.end()) {
    if (value == it->second) {
      return;
    }
  }
  cache_info.common_info[key] = value;
  SaveCacheInfo();
}

void UserDefaultsManager::LoadCacheInfo() const {
  QString config_db_path = GetAppCacheFullPath();
  QFile config_db_file(config_db_path);
  if (!config_db_file.exists()) {
    return;
  }
  if (!config_db_file.open(QIODevice::ReadOnly | QIODevice::Text)) {
    LOG_WARN() << config_db_path.toStdString() << " open failed";
    return;
  }
  QTextStream in(&config_db_file);
  QString config_db_content = in.readAll();
  config_db_file.close();

  auto json = SafeJson::Parse(config_db_content.toStdString());
  json.template get_to<CacheInfo>(cache_info);
}

void UserDefaultsManager::SaveCacheInfo() {
  auto app_data_dir_str = GetAppDataFullPath();
  QDir app_data_dir(app_data_dir_str);
  if (!app_data_dir.exists()) {
    app_data_dir.mkdir(".");
  }

  QString cache_json_str = QString::fromStdString(SafeJson(cache_info).Dump());
  QString app_cache_full_path = GetAppCacheFullPath();
  QFile file(app_cache_full_path);
  if (!file.open(QIODevice::WriteOnly | QIODevice::Text)) {
    LOG_WARN() << app_cache_full_path.toStdString() << " open failed";
    return;
  }
  QTextStream out(&file);
  out << cache_json_str;
  file.close();
}

UserDefaultsManager::UserDefaultsManager() {}

END_NAMESPACE_X_PLAT_LIB_NAME_QT_COMMON
