#pragma once

#include "bzip2_wrapper/bzip2_wrapper_export.h"

// stl
#include <string>

BEGIN_NAMESPACE_BZIP2_WRAPPER

BZIP2_WRAPPER_API const char* GetVersion();

enum Bzip2ErrorCode {
  kOkBzip2Error = 0,
  kUnknownBzip2Error = -1,
  kOpenSrcFileBzip2Error = -101,
  kOpenDestFileBzip2Error = -102,
};
BZIP2_WRAPPER_API Bzip2ErrorCode CompressFile(const std::string& src_file_path, const std::string& dest_file_path);
BZIP2_WRAPPER_API Bzip2ErrorCode DecompressFile(const std::string& src_file_path, const std::string& dest_file_path);

END_NAMESPACE_BZIP2_WRAPPER
