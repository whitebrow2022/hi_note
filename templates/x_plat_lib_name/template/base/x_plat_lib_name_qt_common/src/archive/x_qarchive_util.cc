#include "x_plat_lib_name_qt_common/archive/x_qarchive_util.h"

// quazip
#pragma warning(push)
#pragma warning(disable : 4996)
#include "JlCompress.h"
#pragma warning(pop)

BEGIN_NAMESPACE_X_PLAT_LIB_NAME_QT_COMMON

bool XQArchiveUtil::CompressFiles(const QString& compressed_file_full_path, const QStringList& files) {
  return JlCompress::compressFiles(compressed_file_full_path, files);
}

END_NAMESPACE_X_PLAT_LIB_NAME_QT_COMMON
