#pragma once

#include "x_plat_lib_name_base/hook/hook_util.h"

BEGIN_NAMESPACE_X_PLAT_LIB_NAME_BASE

class HookUtilWin {
 public:
  static bool InjectDll(uint32_t process_id, const std::string& dll_path);
};

END_NAMESPACE_X_PLAT_LIB_NAME_BASE
