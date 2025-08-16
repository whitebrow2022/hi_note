#include "quazip_wrapper/quazip_wrapper.h"

// stl
#include <iostream>
#include <string>

// quazip
#pragma warning(push)
#pragma warning(disable : 4996)
#include "JlCompress.h"
#pragma warning(pop)

BEGIN_NAMESPACE_QUAZIP_WRAPPER

QUAZIP_WRAPPER_API const char* GetVersion() { return "1.0.0.0"; }

QUAZIP_WRAPPER_API QuazipErrorCode CompressFile(const std::string& src_file_path, const std::string& dest_file_path) {
  QuazipErrorCode ret = kUnknownQuazipError;
  QString compressed_file_full_path = QString::fromStdString(dest_file_path);
  QStringList files;
  files.append(QString::fromStdString(src_file_path));
  if (JlCompress::compressFiles(compressed_file_full_path, files)) {
    ret = kOkQuazipError;
  }
  return ret;
}
QUAZIP_WRAPPER_API QuazipErrorCode DecompressFile(const std::string& /*src_file_path*/,
                                                  const std::string& /*dest_file_path*/) {
  QuazipErrorCode ret = kUnknownQuazipError;
  return ret;
}

END_NAMESPACE_QUAZIP_WRAPPER
