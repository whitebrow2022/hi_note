#pragma once

#include <cstdint>
#include <string>

#include "zip7_wrapper/zip7_wrapper_export.h"

BEGIN_NAMESPACE_ZIP7_WRAPPER

class Zip7ProgressCallback {
 public:
  virtual void OnStartWithTotal(const std::string& archive_path, uint64_t total_bytes) = 0;
  virtual void OnProgress(const std::string& archive_path, uint64_t completed_bytes, uint64_t total_bytes) = 0;
  virtual void OnDone(const std::string& archive_path) = 0;
  virtual void OnFileDone(const std::string& archive_path, const std::string& file_path, uint64_t completed_bytes) = 0;
  virtual bool OnCheckBreak() = 0;
};

END_NAMESPACE_ZIP7_WRAPPER
