#pragma once

#include "x_plat_lib_name_base/x_plat_lib_name_base_export.h"

// std
#include <string>
#include <vector>

BEGIN_NAMESPACE_X_PLAT_LIB_NAME_BASE

class X_PLAT_LIB_NAME_BASE_API HookUtil {
 public:
  static bool InjectDll(uint32_t process_id, const std::string& dll_path);
};

END_NAMESPACE_X_PLAT_LIB_NAME_BASE
