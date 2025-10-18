#pragma once

//
#include <Windows.h>

//
#include <string>

HBITMAP CreateHBitmapFromBmpContent(const char* bmp_content, int bmp_content_len);
HCURSOR CreateHCursorFromCurContent(const char* bmp_content, int bmp_content_len);
