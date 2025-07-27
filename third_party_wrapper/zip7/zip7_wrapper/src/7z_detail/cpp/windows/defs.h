#pragma once

#include "7z_detail/cpp/common/my_windows.h"

#ifdef _WIN32
inline BOOL BoolToBOOL(bool v) { return (v ? TRUE : FALSE); }
#endif

inline bool BOOLToBool(BOOL v) { return (v != FALSE); }

inline VARIANT_BOOL BoolToVARIANT_BOOL(bool v) { return (v ? VARIANT_TRUE : VARIANT_FALSE); }
inline bool VARIANT_BOOLToBool(VARIANT_BOOL v) { return (v != VARIANT_FALSE); }
