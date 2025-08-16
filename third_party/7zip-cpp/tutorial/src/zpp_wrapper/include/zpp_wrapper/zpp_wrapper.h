#pragma once

#include "zpp_wrapper/zpp_wrapper_export.h"

// stl
#include <string>

BEGIN_NAMESPACE_ZPP_WRAPPER

ZPP_WRAPPER_API const char* GetVersion();

ZPP_WRAPPER_API void Test7zpp(const std::string& src_file, const std::string& working_dir);

END_NAMESPACE_ZPP_WRAPPER
