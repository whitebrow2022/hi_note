#include "x_plat_lib_name_base/x_plat_lib_name_base.h"

#if defined(WIN32)
#include <Windows.h>
#endif

BEGIN_NAMESPACE_X_PLAT_LIB_NAME_BASE

X_PLAT_LIB_NAME_BASE_API const char *GetVersion() { return ""; }

END_NAMESPACE_X_PLAT_LIB_NAME_BASE
