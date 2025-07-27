#pragma once

#include "zlib_wrapper/zlib_wrapper_export.h"

// stl
#include <string>

BEGIN_NAMESPACE_ZLIB_WRAPPER

ZLIB_WRAPPER_API const char* GetVersion();

enum ZlibErrorCode {
  kOkZlibError = 0,
  kUnknownZlibError = -1,
  kOpenSrcFileZlibError = -101,
  kOpenDestFileZlibError = -102,
};
ZLIB_WRAPPER_API ZlibErrorCode CompressFile(const std::string& src_file_path, const std::string& dest_file_path);
ZLIB_WRAPPER_API ZlibErrorCode DecompressFile(const std::string& src_file_path, const std::string& dest_file_path);

END_NAMESPACE_ZLIB_WRAPPER
