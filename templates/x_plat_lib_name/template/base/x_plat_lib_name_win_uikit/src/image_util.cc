#include "image_util.h"

//
#include <Windows.h>

//
#include <fstream>
#include <iostream>
#include <sstream>
#include <streambuf>
#include <vector>

//
#include "x_plat_lib_name_base/log/logger.h"

namespace {
void WriteBinaryToFile(const wchar_t* filename, const BYTE* data, DWORD data_size) {
  HANDLE hfile = CreateFileW(filename, GENERIC_WRITE, 0, nullptr, CREATE_ALWAYS, FILE_ATTRIBUTE_NORMAL, nullptr);

  if (hfile == INVALID_HANDLE_VALUE) {
    LOG_ERROR() << "Failed to create file. (Error Code: " << GetLastError() << ")";
    return;
  }

  DWORD bytes_written = 0;
  BOOL success = WriteFile(hfile, data, data_size, &bytes_written, nullptr);

  if (!success || bytes_written != data_size) {
    LOG_ERROR() << "Failed to write to file. (Error Code: " << GetLastError() << ")";
  }

  CloseHandle(hfile);
}
}  // namespace

HBITMAP CreateHBitmapFromBmpContent(const char* bmp_content, int bmp_content_len) {
  std::vector<char> buffer(bmp_content_len);
  memcpy(buffer.data(), bmp_content, bmp_content_len);

  PBITMAPFILEHEADER file_header = reinterpret_cast<PBITMAPFILEHEADER>(buffer.data());
  if (file_header->bfType != 0x4D42) {  // "BM"
    return nullptr;
  }

  PBITMAPINFOHEADER info_header = reinterpret_cast<PBITMAPINFOHEADER>(buffer.data() + sizeof(BITMAPFILEHEADER));
  void* pixel_data = buffer.data() + file_header->bfOffBits;

  HDC hdc = GetDC(nullptr);
  HBITMAP hbitmap = CreateDIBitmap(hdc, info_header, CBM_INIT, pixel_data, reinterpret_cast<PBITMAPINFO>(info_header),
                                   DIB_RGB_COLORS);
  ReleaseDC(nullptr, hdc);

  return hbitmap;
}

HCURSOR CreateHCursorFromCurContent(const char* bmp_content, int bmp_content_len) {
  wchar_t temp_path[MAX_PATH] = {0};
  DWORD temp_path_len = GetTempPathW(MAX_PATH, temp_path);
  if (temp_path_len == 0 || temp_path_len > MAX_PATH) {
    LOG_ERROR() << "Failed to get temp path.";
    return nullptr;
  }
  wchar_t temp_file_path[MAX_PATH] = {0};
  if (GetTempFileNameW(temp_path, L"cur", 0, temp_file_path) == 0) {
    LOG_ERROR() << "Failed to generate temp file name.";
    return nullptr;
  }

  WriteBinaryToFile(temp_file_path, reinterpret_cast<const BYTE*>(bmp_content), bmp_content_len);

  HCURSOR hcursor = LoadCursorFromFileW(temp_file_path);

  if (DeleteFileW(temp_file_path)) {
    LOG_ERROR() << "Failed to delete temporary file. Error: " << GetLastError();
  }

  return hcursor;
}
