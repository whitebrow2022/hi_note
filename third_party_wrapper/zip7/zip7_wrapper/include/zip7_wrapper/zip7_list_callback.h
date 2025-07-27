#pragma once

#include <cstdint>
#include <string>

#include "zip7_wrapper/zip7_wrapper_export.h"

BEGIN_NAMESPACE_ZIP7_WRAPPER

class Zip7ListCallback {
 public:
  virtual void OnListingDone(const std::string& archive_path) = 0;
  virtual bool OnCheckBreak() = 0;
};

END_NAMESPACE_ZIP7_WRAPPER
