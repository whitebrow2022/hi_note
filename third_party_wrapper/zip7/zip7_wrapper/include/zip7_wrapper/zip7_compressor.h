#pragma once

#include "zip7_wrapper/zip7_wrapper_export.h"

//
#include "zip7_wrapper/zip7_define.h"
#include "zip7_wrapper/zip7_progress_callback.h"

BEGIN_NAMESPACE_ZIP7_WRAPPER

class ZIP7_WRAPPER_API ZipCompressor {
 public:
  ZipCompressor();
  ~ZipCompressor();

 public:
  bool CompressArchive(const std::string& src_dir, const std::string& dst_archive_path,
                       Zip7ProgressCallback* callback = nullptr);
};

END_NAMESPACE_ZIP7_WRAPPER
