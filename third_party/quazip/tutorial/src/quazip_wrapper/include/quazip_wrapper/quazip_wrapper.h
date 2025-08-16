#pragma once

#include "quazip_wrapper/quazip_wrapper_export.h"

// stl
#include <string>

BEGIN_NAMESPACE_QUAZIP_WRAPPER

QUAZIP_WRAPPER_API const char* GetVersion();

enum QuazipErrorCode {
  kOkQuazipError = 0,
  kUnknownQuazipError = -1,
  kOpenSrcFileQuazipError = -101,
  kOpenDestFileQuazipError = -102,
};
QUAZIP_WRAPPER_API QuazipErrorCode CompressFile(const std::string& src_file_path, const std::string& dest_file_path);
QUAZIP_WRAPPER_API QuazipErrorCode DecompressFile(const std::string& src_file_path, const std::string& dest_file_path);

END_NAMESPACE_QUAZIP_WRAPPER
