#pragma once

#include "7z_detail/cpp/common/my_string.h"

void GetCpuName_MultiLine(AString &s, AString &registers);

void GetOsInfoText(AString &sRes);
void GetSystemInfoText(AString &s);
void PrintSize_KMGT_Or_Hex(AString &s, UInt64 v);

void GetCompiler(AString &s);
void GetVirtCpuid(AString &s);
