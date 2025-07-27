#pragma once

#include "zip7_wrapper/zip7_wrapper_export.h"

//
#include <string>

//
#include "7z_detail/cpp/7zip/ui/common/archive_command_line.h"
#include "7z_detail/cpp/common/my_string.h"

BEGIN_NAMESPACE_ZIP7_WRAPPER

class Zip7BaseImpl {
 public:
  Zip7BaseImpl();
  virtual ~Zip7BaseImpl();
};

END_NAMESPACE_ZIP7_WRAPPER
