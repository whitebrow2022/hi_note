#include "zlib_wrapper/zlib_wrapper.h"

// stl
#include <string>

// zlib impl
#include "zpipe.h"

//
#include "zlib.h"

BEGIN_NAMESPACE_ZLIB_WRAPPER

ZLIB_WRAPPER_API const char* GetVersion() { return "1.0.0.0"; }

ZLIB_WRAPPER_API ZlibErrorCode CompressFile(const std::string& src_file_path, const std::string& dest_file_path) {
  FILE* src_file = nullptr;
  FILE* dest_file = nullptr;
  int zret = Z_OK;
  ZlibErrorCode ret = kOkZlibError;
  do {
    src_file = fopen(src_file_path.c_str(), "rb");
    if (!src_file) {
      ret = kOpenSrcFileZlibError;
      break;
    }
    dest_file = fopen(dest_file_path.c_str(), "wb");
    if (!dest_file) {
      ret = kOpenDestFileZlibError;
      break;
    }
    zret = def(src_file, dest_file, Z_DEFAULT_COMPRESSION);
    switch (zret) {
      case Z_OK: {
        ret = kOkZlibError;
        break;
      }
      case Z_ERRNO: {
        ret = kUnknownZlibError;
        break;
      }
      default: {
        ret = kUnknownZlibError;
        break;
      }
    }
  } while (false);
  if (src_file) {
    fclose(src_file);
  }
  if (dest_file) {
    fclose(dest_file);
  }
  return ret;
}
ZLIB_WRAPPER_API ZlibErrorCode DecompressFile(const std::string& src_file_path, const std::string& dest_file_path) {
  FILE* src_file = nullptr;
  FILE* dest_file = nullptr;
  int zret = Z_OK;
  ZlibErrorCode ret = kOkZlibError;
  do {
    src_file = fopen(src_file_path.c_str(), "rb");
    if (!src_file) {
      ret = kOpenSrcFileZlibError;
      break;
    }
    dest_file = fopen(dest_file_path.c_str(), "wb");
    if (!dest_file) {
      ret = kOpenDestFileZlibError;
      break;
    }
    zret = inf(src_file, dest_file);
    switch (zret) {
      case Z_OK: {
        ret = kOkZlibError;
        break;
      }
      case Z_ERRNO: {
        ret = kUnknownZlibError;
        break;
      }
      default: {
        ret = kUnknownZlibError;
        break;
      }
    }
  } while (false);
  if (src_file) {
    fclose(src_file);
  }
  if (dest_file) {
    fclose(dest_file);
  }
  return ret;
}

END_NAMESPACE_ZLIB_WRAPPER
