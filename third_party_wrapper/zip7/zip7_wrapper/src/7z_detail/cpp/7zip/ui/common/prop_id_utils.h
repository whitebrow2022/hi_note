#pragma once

#include "7z_detail/cpp/common/my_string.h"

// provide at least 64 bytes for buffer including zero-end
void ConvertPropertyToShortString2(char *dest, const PROPVARIANT &propVariant, PROPID propID, int level = 0) throw();
void ConvertPropertyToString2(UString &dest, const PROPVARIANT &propVariant, PROPID propID, int level = 0);

bool ConvertNtReparseToString(const Byte *data, size_t size, UString &s);
void ConvertNtSecureToString(const Byte *data, size_t size, AString &s);
bool CheckNtSecure(const Byte *data, size_t size) throw();

void ConvertWinAttribToString(char *s, UInt32 wa) throw();
