#include "x_plat_lib_name_base/hook/hook_util.h"

//
#if defined(WIN32)
#include "win/hook_util_win.h"
#endif

BEGIN_NAMESPACE_X_PLAT_LIB_NAME_BASE

bool HookUtil::InjectDll(uint32_t process_id, const std::string& dll_path) {
#if defined(WIN32)
  return HookUtilWin::InjectDll(process_id, dll_path);
#else
  return false;
#endif
}

END_NAMESPACE_X_PLAT_LIB_NAME_BASE
