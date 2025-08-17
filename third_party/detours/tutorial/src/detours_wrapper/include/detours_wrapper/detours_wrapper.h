#pragma once

#include "detours_wrapper/detours_wrapper_export.h"

// stl
#include <string>

BEGIN_NAMESPACE_DETOURS_WRAPPER

DETOURS_WRAPPER_API const char* GetVersion();

DETOURS_WRAPPER_API void InitHook();
DETOURS_WRAPPER_API void UninitHook();

END_NAMESPACE_DETOURS_WRAPPER
