#pragma once

#include "x_plat_lib_name_base/x_plat_lib_name_base_export.h"

// std
#include <string>
#include <vector>

BEGIN_NAMESPACE_X_PLAT_LIB_NAME_BASE

class X_PLAT_LIB_NAME_BASE_API ProcessUtil {
 public:
  struct ProcessInfo {
    std::string process_path;
    std::string process_cmdline;
  };

 public:
  static std::vector<ProcessInfo> CollectRunningProcessInfo();
};

END_NAMESPACE_X_PLAT_LIB_NAME_BASE
