#pragma once

#include "x_plat_lib_name_qt_common/x_plat_lib_name_qt_common_export.h"

// qt headers
#include <QString>

BEGIN_NAMESPACE_X_PLAT_LIB_NAME_QT_COMMON

class XQArchiveImpl;
class X_PLAT_LIB_NAME_QT_COMMON_API XQArchive {
 public:
  XQArchive();
  ~XQArchive();

 public:
  bool Open(const QString& compressed_file_full_path);
  void Close();

  /// Compress(Add) a single file.
  /**
    \param file_name The full path to the source file.
    \param file_dest The full name of the file inside the archive.
    \return true if success, false otherwise.
    */
  bool Compress(const QString& file_name, const QString& file_dest);

 private:
  XQArchiveImpl* impl_{nullptr};
};

END_NAMESPACE_X_PLAT_LIB_NAME_QT_COMMON
