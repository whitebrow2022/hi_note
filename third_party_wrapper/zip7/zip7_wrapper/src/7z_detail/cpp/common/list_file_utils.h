#pragma once

#include "7z_detail/cpp/common/my_string.h"
#include "7z_detail/cpp/common/my_types.h"

#define Z7_WIN_CP_UTF16 1200
#define Z7_WIN_CP_UTF16BE 1201

// bool ReadNamesFromListFile(CFSTR fileName, UStringVector &strings, UINT codePage = CP_OEMCP);

// = CP_OEMCP
bool ReadNamesFromListFile2(CFSTR fileName, UStringVector &strings, UINT codePage, DWORD &lastError);
