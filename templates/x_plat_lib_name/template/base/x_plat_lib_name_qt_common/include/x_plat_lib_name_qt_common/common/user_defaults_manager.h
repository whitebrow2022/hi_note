#pragma once

#include "x_plat_lib_name_qt_common/x_plat_lib_name_qt_common_export.h"

//
#include <QString>

BEGIN_NAMESPACE_X_PLAT_LIB_NAME_QT_COMMON

class X_PLAT_LIB_NAME_QT_COMMON_API UserDefaultsManager {
 public:
  static UserDefaultsManager& GetInstance();

 public:
  QString GetValue(const QString& key, const QString& defaultValue = "") const;
  void SetValue(const QString& key, const QString& value);

 private:
  void LoadCacheInfo() const;
  void SaveCacheInfo();

 private:
  UserDefaultsManager();
};

END_NAMESPACE_X_PLAT_LIB_NAME_QT_COMMON
