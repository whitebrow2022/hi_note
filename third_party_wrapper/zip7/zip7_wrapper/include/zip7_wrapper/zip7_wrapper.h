#pragma once

#include "zip7_wrapper/zip7_wrapper_export.h"

// std
#include <string>
#include <vector>

BEGIN_NAMESPACE_ZIP7_WRAPPER

ZIP7_WRAPPER_API void InitZip7(const std::string& zip7_dll_dir);
ZIP7_WRAPPER_API void UnInitZip7();

END_NAMESPACE_ZIP7_WRAPPER
