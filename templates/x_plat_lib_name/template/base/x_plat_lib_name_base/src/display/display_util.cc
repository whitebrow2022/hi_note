#include "x_plat_lib_name_base/display/display_util.h"

// other headers
#include "win/screen_win.h"

BEGIN_NAMESPACE_X_PLAT_LIB_NAME_BASE

float DisplayUtil::GetDpiScaleForPrimaryMonitor() {
#if defined(WIN32)
  return ScreenWin::GetDpiScaleForPrimaryMonitor();
#else
  return 1.0f;
#endif
}

END_NAMESPACE_X_PLAT_LIB_NAME_BASE
