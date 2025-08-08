#pragma once

// stl
#include <string>

std::string Utf16ToUtf8(const std::wstring& utf16_str);

std::string GetAppCacheDir();

std::string GetAppExeDir();

std::string GetAppExeName();
