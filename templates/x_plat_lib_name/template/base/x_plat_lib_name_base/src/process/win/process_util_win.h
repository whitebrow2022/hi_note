#pragma once

#include "x_plat_lib_name_base/process/process_util.h"

BEGIN_NAMESPACE_X_PLAT_LIB_NAME_BASE

class ProcessUtilWin {
 public:
  static std::vector<ProcessUtil::ProcessInfo> CollectRunningProcessInfo();
};

END_NAMESPACE_X_PLAT_LIB_NAME_BASE
