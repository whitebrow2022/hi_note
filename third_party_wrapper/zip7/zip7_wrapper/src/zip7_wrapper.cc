#include "zip7_wrapper/zip7_wrapper.h"

#include "7z_detail/cpp/common/my_string.h"
#include "7z_detail/cpp/common/utf_convert.h"

extern FString g_zip_dll_dir;

FString g_zip_dll_dir;

BEGIN_NAMESPACE_ZIP7_WRAPPER

ZIP7_WRAPPER_API void InitZip7(const std::string& zip_dll_dir) {
  AString zip7_dll_dir(zip_dll_dir.c_str());
#if defined(WIN32)
  ConvertUTF8ToUnicode(zip7_dll_dir, g_zip_dll_dir);
#else
  g_zip_dll_dir = zip7_dll_dir;
#endif
#if defined(WIN32)
  OutputDebugStringA("InitZip7");
  OutputDebugStringW((const wchar_t*)(g_zip_dll_dir));
#endif
}
ZIP7_WRAPPER_API void UnInitZip7() {
#if defined(WIN32)
  OutputDebugStringA("UnInitZip7");
#endif
  g_zip_dll_dir.Empty();
}

END_NAMESPACE_ZIP7_WRAPPER
