#include "x_plat_lib_name_base/process/process_util.h"

//
#if defined(WIN32)
#include "win/process_util_win.h"
#endif

BEGIN_NAMESPACE_X_PLAT_LIB_NAME_BASE

std::vector<ProcessUtil::ProcessInfo> ProcessUtil::CollectRunningProcessInfo() {
#if defined(WIN32)
  return ProcessUtilWin::CollectRunningProcessInfo();
#else
  return {};
#endif
}

END_NAMESPACE_X_PLAT_LIB_NAME_BASE
