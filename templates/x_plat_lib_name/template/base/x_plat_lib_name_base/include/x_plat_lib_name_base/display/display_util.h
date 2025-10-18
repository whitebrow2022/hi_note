#pragma once

#include "x_plat_lib_name_base/x_plat_lib_name_base_export.h"

// stl headers

BEGIN_NAMESPACE_X_PLAT_LIB_NAME_BASE

class X_PLAT_LIB_NAME_BASE_API DisplayUtil {
 public:
  static float GetDpiScaleForPrimaryMonitor();
};

END_NAMESPACE_X_PLAT_LIB_NAME_BASE
