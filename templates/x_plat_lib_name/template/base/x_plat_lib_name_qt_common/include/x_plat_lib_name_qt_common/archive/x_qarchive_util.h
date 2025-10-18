#pragma once

#include "x_plat_lib_name_qt_common/x_plat_lib_name_qt_common_export.h"

// qt headers
#include <QString>

BEGIN_NAMESPACE_X_PLAT_LIB_NAME_QT_COMMON

class X_PLAT_LIB_NAME_QT_COMMON_API XQArchiveUtil {
 public:
  static bool CompressFiles(const QString& compressed_file_full_path, const QStringList& files);
};

END_NAMESPACE_X_PLAT_LIB_NAME_QT_COMMON
