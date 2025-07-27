#pragma once

#include "7z_detail/c/7z_types.h"

EXTERN_C_BEGIN

#ifdef _WIN32

void My_SetDefaultDllDirectories(void);
void LoadSecurityDlls(void);

#endif

EXTERN_C_END
