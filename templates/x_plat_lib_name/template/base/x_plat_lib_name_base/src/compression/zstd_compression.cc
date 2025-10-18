#include "x_plat_lib_name_base/compression/zstd_compression.h"

//
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/stat.h>
#include <sys/types.h>

//
#include <filesystem>
#include <fstream>
#include <vector>

//
#include "zstd.h"

BEGIN_NAMESPACE_X_PLAT_LIB_NAME_BASE

X_PLAT_LIB_NAME_BASE_API bool IsZstdCompressed(std::string_view u8_file_path_sv) {
  std::u8string u8str(reinterpret_cast<const char8_t*>(u8_file_path_sv.data()), u8_file_path_sv.size());
  std::filesystem::path file_path = u8str;
  std::ifstream file(file_path, std::ios::binary);
  if (!file.is_open()) {
    return false;
  }

  // Magic_Number : 4 Bytes, little-endian format. Value : 0xFD2FB528
  unsigned char buffer[4] = {0};
  file.read(reinterpret_cast<char*>(buffer), 4);

  bool ret = (buffer[3] == 0xFD && buffer[2] == 0x2F && buffer[1] == 0xB5 && buffer[0] == 0x28);
  return ret;
}

X_PLAT_LIB_NAME_BASE_API std::pair<std::unique_ptr<char[]>, size_t> ZstdDecompress(
    std::string_view compressed_bytes_sv) {
  std::pair<std::unique_ptr<char[]>, size_t> decomp_ret(nullptr, 0);
  if (compressed_bytes_sv.empty()) {
    return decomp_ret;
  }

  size_t full_length = compressed_bytes_sv.size();
  size_t half_Length = full_length / 2;

  size_t uncomp_length = full_length;
  char* uncomp = (char*)calloc(sizeof(char), uncomp_length);  // NOLINT

  ZSTD_DCtx* const dctx = ZSTD_createDCtx();

  ZSTD_inBuffer input = {compressed_bytes_sv.data(), compressed_bytes_sv.size(), 0};
  ZSTD_outBuffer output = {NULL, compressed_bytes_sv.size(), 0};
  bool done = false;

  while (!done) {
    if (output.pos >= uncomp_length) {
      char* uncomp2 = (char*)calloc(sizeof(char), uncomp_length + half_Length);  // NOLINT
      memcpy(uncomp2, uncomp, uncomp_length);
      uncomp_length += half_Length;
      free(uncomp);
      uncomp = uncomp2;
    }

    output.size = uncomp_length;
    output.dst = uncomp;
    size_t ret = ZSTD_decompressStream(dctx, &output, &input);

    if (ZSTD_isError(ret)) {
      break;
    }

    if (input.pos == input.size) {
      done = true;
    }
  }

  ZSTD_freeDCtx(dctx);

  decomp_ret.second = output.pos;

  std::unique_ptr<char[]> out_buffer(uncomp);
  decomp_ret.first = std::move(out_buffer);

  return decomp_ret;
}

END_NAMESPACE_X_PLAT_LIB_NAME_BASE
