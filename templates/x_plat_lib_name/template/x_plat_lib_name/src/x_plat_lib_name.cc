#include "x_plat_lib_name/x_plat_lib_name.h"

#if defined(WIN32)
#include <Windows.h>
#endif

BEGIN_NAMESPACE_X_PLAT_LIB_NAME

X_PLAT_LIB_NAME_API const char *GetVersion() { return ""; }

END_NAMESPACE_X_PLAT_LIB_NAME
