#pragma once

#include <string>

#include "zip7_wrapper/zip7_wrapper_export.h"

//
#include "zip7_wrapper/zip7_define.h"
#include "zip7_wrapper/zip7_progress_callback.h"

BEGIN_NAMESPACE_ZIP7_WRAPPER

class Zip7Extractor {
 public:
  ZIP7_WRAPPER_API Zip7Extractor();
  ZIP7_WRAPPER_API ~Zip7Extractor();

 public:
  ZIP7_WRAPPER_API bool ExtractArchive(const std::string& archive_path, const std::string& archive_dir,
                                       Zip7ProgressCallback* callback = nullptr);
  ZIP7_WRAPPER_API EZip7ErrorCode GetErrorInfo(std::string& err_msg) const;

 private:
  std::string err_msg_;
  EZip7ErrorCode err_code_;
};

END_NAMESPACE_ZIP7_WRAPPER
