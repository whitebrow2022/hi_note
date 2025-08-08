#include "bzip2_wrapper/bzip2_wrapper.h"

// stl
#include <iostream>
#include <string>

//
#include "bzlib.h"

#define CHUNK 4096

BEGIN_NAMESPACE_BZIP2_WRAPPER

BZIP2_WRAPPER_API const char* GetVersion() { return "1.0.0.0"; }

BZIP2_WRAPPER_API Bzip2ErrorCode CompressFile(const std::string& src_file_path, const std::string& dest_file_path) {
  FILE* src_file = nullptr;
  FILE* dest_file = nullptr;
  BZFILE* bz_file = nullptr;
  int bz_error = BZ_OK;
  Bzip2ErrorCode ret = kUnknownBzip2Error;
  do {
    src_file = fopen(src_file_path.c_str(), "rb");
    if (!src_file) {
      ret = kOpenSrcFileBzip2Error;
      break;
    }
    dest_file = fopen(dest_file_path.c_str(), "wb");
    if (!dest_file) {
      ret = kOpenDestFileBzip2Error;
      break;
    }

    // Open a bzip2 compression stream
    // Parameters: error, file pointer, block size (1-9), verbosity (0-4), work factor (0-250)
    bz_file = BZ2_bzWriteOpen(&bz_error, dest_file, 9, 0, 30);
    if (bz_error != BZ_OK) {
      std::cerr << "Error opening bzip2 stream for compression: " << bz_error << std::endl;
      break;
    }

    bool bz_compress_success = true;
    char buffer[CHUNK];
    do {
      int avail_in = (int)fread(buffer, 1, CHUNK, src_file);
      if (avail_in <= 0) {
        break;
      }

      BZ2_bzWrite(&bz_error, bz_file, buffer, avail_in);
      if (bz_error != BZ_OK) {
        bz_compress_success = false;
        std::cerr << "Error writing to bzip2 stream: " << bz_error << std::endl;
        break;
      }

    } while (true);
    if (!bz_compress_success) {
      break;
    }
    ret = kOkBzip2Error;
  } while (false);
  if (bz_file) {
    BZ2_bzWriteClose(&bz_error, bz_file, 0, NULL, NULL);
    if (bz_error != BZ_OK) {
      std::cerr << "Error closing bzip2 stream: " << bz_error << std::endl;
    }
  }
  if (src_file) {
    fclose(src_file);
  }
  if (dest_file) {
    fclose(dest_file);
  }
  return ret;
}
BZIP2_WRAPPER_API Bzip2ErrorCode DecompressFile(const std::string& src_file_path, const std::string& dest_file_path) {
  FILE* src_file = nullptr;
  FILE* dest_file = nullptr;
  BZFILE* bz_file = nullptr;
  int bz_error = BZ_OK;
  Bzip2ErrorCode ret = kUnknownBzip2Error;
  do {
    src_file = fopen(src_file_path.c_str(), "rb");
    if (!src_file) {
      ret = kOpenSrcFileBzip2Error;
      break;
    }
    dest_file = fopen(dest_file_path.c_str(), "wb");
    if (!dest_file) {
      ret = kOpenDestFileBzip2Error;
      break;
    }

    // decompress
    // Open a bzip2 decompression stream
    // Parameters: error, file pointer, verbosity (0-4), small (0/1)
    bz_file = BZ2_bzReadOpen(&bz_error, src_file, 0, 0, 0, 0);
    if (bz_error != BZ_OK) {
      std::cerr << "Error opening bzip2 stream for decompression: " << bz_error << std::endl;
      break;
    }
    bool bz_decompress_success = true;
    char buffer[CHUNK];
    int bytes_read;
    while ((bytes_read = BZ2_bzRead(&bz_error, bz_file, buffer, sizeof(buffer))) > 0) {
      size_t writted = fwrite(buffer, 1, bytes_read, dest_file);
      if (writted != bytes_read) {
        bz_decompress_success = false;
        break;
      }
      if (bz_error == BZ_STREAM_END) {
        break;
      }
    }
    if (bz_error != BZ_STREAM_END && bz_error != BZ_OK) {  // BZ_STREAM_END indicates successful end of stream
      std::cerr << "Error reading from bzip2 stream during decompression: " << bz_error << std::endl;
      break;
    }
    if (!bz_decompress_success) {
      break;
    }
    ret = kOkBzip2Error;
  } while (false);
  if (bz_file) {
    BZ2_bzReadClose(&bz_error, bz_file);
    if (bz_error != BZ_OK) {
      std::cerr << "Error closing bzip2 stream: " << bz_error << std::endl;
    }
  }
  if (src_file) {
    fclose(src_file);
  }
  if (dest_file) {
    fclose(dest_file);
  }
  return ret;
}

END_NAMESPACE_BZIP2_WRAPPER
