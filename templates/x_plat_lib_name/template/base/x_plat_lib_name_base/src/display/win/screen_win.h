#pragma once

#include "x_plat_lib_name_base/display/display_util.h"

BEGIN_NAMESPACE_X_PLAT_LIB_NAME_BASE

class ScreenWin {
 public:
  static float GetDpiScaleForMonitor(void* monitor);
  static float GetDpiScaleForPrimaryMonitor();
};

END_NAMESPACE_X_PLAT_LIB_NAME_BASE
