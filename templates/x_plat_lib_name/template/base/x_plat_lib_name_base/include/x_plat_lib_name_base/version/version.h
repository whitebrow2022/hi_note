#pragma once

#include "x_plat_lib_name_base/x_plat_lib_name_base_export.h"

// stl headers
#include <string>

BEGIN_NAMESPACE_X_PLAT_LIB_NAME_BASE

X_PLAT_LIB_NAME_BASE_API std::string GetFileVersion(const std::string& full_file_path);
X_PLAT_LIB_NAME_BASE_API std::string GetAppVersion();
X_PLAT_LIB_NAME_BASE_API std::string GetSystemVersion();

END_NAMESPACE_X_PLAT_LIB_NAME_BASE
