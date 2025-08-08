#pragma once

#include "zstd_wrapper/zstd_wrapper_export.h"

// stl
#include <string>

BEGIN_NAMESPACE_ZSTD_WRAPPER

ZSTD_WRAPPER_API const char* GetVersion();

enum ZstdErrorCode {
  kOkZstdError = 0,
  kUnknownZstdError = -1,
  kOpenSrcFileZstdError = -101,
  kOpenDestFileZstdError = -102,
};
ZSTD_WRAPPER_API ZstdErrorCode CompressFile(const std::string& src_file_path, const std::string& dest_file_path);
ZSTD_WRAPPER_API ZstdErrorCode DecompressFile(const std::string& src_file_path, const std::string& dest_file_path);

END_NAMESPACE_ZSTD_WRAPPER
