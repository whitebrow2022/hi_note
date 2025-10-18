#include "x_plat_lib_name_base/compression/zlib_compression.h"

//
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/stat.h>
#include <sys/types.h>

// stl
#include <filesystem>
#include <fstream>
#include <vector>

// zlib
#include "zlib.h"

BEGIN_NAMESPACE_X_PLAT_LIB_NAME_BASE

X_PLAT_LIB_NAME_BASE_API std::pair<std::unique_ptr<char[]>, size_t> ZlibDecompress(
    std::string_view compressed_bytes_sv) {
  std::pair<std::unique_ptr<char[]>, size_t> decomp_ret(nullptr, 0);
  if (compressed_bytes_sv.empty()) {
    return decomp_ret;
  }

  uint32_t full_length = static_cast<uint32_t>(compressed_bytes_sv.size());

  uint32_t uncomp_length = full_length;
  char* uncomp = (char*)calloc(sizeof(char), uncomp_length);  // NOLINT

  z_stream strm;
  strm.next_in = (Bytef*)(compressed_bytes_sv.data());  // NOLINT
  strm.avail_in = static_cast<uint32_t>(compressed_bytes_sv.size());
  strm.total_out = 0;
  strm.zalloc = Z_NULL;
  strm.zfree = Z_NULL;

  bool done = false;

  if (inflateInit2(&strm, 15 + 32) != Z_OK) {
    free(uncomp);
    return decomp_ret;
  }

  uint32_t half_length = full_length / 2;
  while (!done) {
    // If our output buffer is too small
    if (strm.total_out >= uncomp_length) {
      // Increase size of output buffer
      char* uncomp2 = (char*)calloc(sizeof(char), static_cast<size_t>(uncomp_length + half_length));  // NOLINT
      memcpy(uncomp2, uncomp, uncomp_length);
      uncomp_length += half_length;
      free(uncomp);
      uncomp = uncomp2;
    }

    strm.next_out = (Bytef*)(uncomp + strm.total_out);  // NOLINT
    strm.avail_out = uncomp_length - strm.total_out;

    // Inflate another chunk.
    int err = inflate(&strm, Z_NO_FLUSH);
    if (err == Z_STREAM_END) {
      done = true;
    } else if (err != Z_OK) {
      break;
    }
  }

  if (inflateEnd(&strm) != Z_OK) {
    free(uncomp);
    return decomp_ret;
  }

  if (strm.total_out == 0 || uncomp == nullptr) {
    return decomp_ret;
  }

  decomp_ret.second = strm.total_out;

  std::unique_ptr<char[]> out_buffer(uncomp);
  decomp_ret.first = std::move(out_buffer);

  return decomp_ret;
}

X_PLAT_LIB_NAME_BASE_API std::string ZlibCompress(std::string_view origin_bytes_view) {
  std::string comp_ret;
  if (origin_bytes_view.empty()) {
    return comp_ret;
  }

  z_stream strm;
  strm.zalloc = Z_NULL;
  strm.zfree = Z_NULL;
  strm.opaque = Z_NULL;
  deflateInit(&strm, Z_DEFAULT_COMPRESSION);  // Initialize compressor

  constexpr int output_buffer_size = 4096;
  std::unique_ptr<char[]> output_buff(new char[output_buffer_size]);
  char* output_buffer_ptr = output_buff.get();

  int flush_type = 0;
  int processed_data_size = 0;
  do {
    int curr_process_data_size = output_buffer_size;
    flush_type = Z_NO_FLUSH;
    int unprocessed_data_size = (uInt)origin_bytes_view.size() - processed_data_size;
    if (curr_process_data_size > unprocessed_data_size) {
      curr_process_data_size = unprocessed_data_size;
      flush_type = Z_FINISH;
    }
    strm.avail_in = curr_process_data_size;                                 // Size of input data
    strm.next_in = (Bytef*)origin_bytes_view.data() + processed_data_size;  // Pointer to input data
    processed_data_size += curr_process_data_size;

    // Loop to compress data in chunks if necessary
    do {
      strm.avail_out = output_buffer_size;        // Size of output buffer
      strm.next_out = (Bytef*)output_buffer_ptr;  // Pointer to output buffer

      int ret = deflate(&strm, flush_type);  // Compress data (Z_FINISH for final block)
      if (ret == Z_STREAM_ERROR) {
        break;
      }

      // Write the compressed data from output_buffer_ptr to the file
      // The amount written is output_buffer_size - strm.avail_out
      comp_ret.append(output_buffer_ptr, output_buffer_size - strm.avail_out);
    } while (strm.avail_out == 0);  // Continue if output buffer was full
  } while (flush_type != Z_FINISH);

  deflateEnd(&strm);  // Clean up compressor

  return comp_ret;
}

END_NAMESPACE_X_PLAT_LIB_NAME_BASE
