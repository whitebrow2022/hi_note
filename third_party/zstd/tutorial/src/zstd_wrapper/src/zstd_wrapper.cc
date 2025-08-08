#include "zstd_wrapper/zstd_wrapper.h"

// stl
#include <string>

//
#include "util.h"
#include "zstd.h"

#define CHUNK 16384

BEGIN_NAMESPACE_ZSTD_WRAPPER

ZSTD_WRAPPER_API const char* GetVersion() { return "1.0.0.0"; }

ZSTD_WRAPPER_API ZstdErrorCode CompressFile(const std::string& src_file_path, const std::string& dest_file_path) {
  FILE* src_file = nullptr;
  FILE* dest_file = nullptr;
  ZSTD_CStream* cctx = nullptr;
  ZstdErrorCode ret = kUnknownZstdError;
  do {
    src_file = fopen(src_file_path.c_str(), "rb");
    if (!src_file) {
      ret = kOpenSrcFileZstdError;
      break;
    }
    dest_file = fopen(dest_file_path.c_str(), "wb");
    if (!dest_file) {
      ret = kOpenDestFileZstdError;
      break;
    }

    // compress
    cctx = ZSTD_createCCtx();
    if (!cctx) {
      break;
    }
    /* always enable content size when available (note: supposed to be default) */
    ZSTD_CCtx_setParameter(cctx, ZSTD_c_contentSizeFlag, 1);
    ZSTD_CCtx_setParameter(cctx, ZSTD_c_dictIDFlag, 1);
    ZSTD_CCtx_setParameter(cctx, ZSTD_c_checksumFlag, 1);
    /* compression level */
    ZSTD_CCtx_setParameter(cctx, ZSTD_c_compressionLevel, 3);
    /* max compressed block size */
    ZSTD_CCtx_setParameter(cctx, ZSTD_c_targetCBlockSize, 0);
    /* long distance matching */
    ZSTD_CCtx_setParameter(cctx, ZSTD_c_enableLongDistanceMatching, 0);
    ZSTD_CCtx_setParameter(cctx, ZSTD_c_ldmHashLog, 0);
    ZSTD_CCtx_setParameter(cctx, ZSTD_c_ldmMinMatch, 0);
    /* compression parameters */
    ZSTD_CCtx_setParameter(cctx, ZSTD_c_windowLog, 0);
    ZSTD_CCtx_setParameter(cctx, ZSTD_c_chainLog, 0);
    ZSTD_CCtx_setParameter(cctx, ZSTD_c_hashLog, 0);
    ZSTD_CCtx_setParameter(cctx, ZSTD_c_searchLog, 0);
    ZSTD_CCtx_setParameter(cctx, ZSTD_c_minMatch, 0);
    ZSTD_CCtx_setParameter(cctx, ZSTD_c_targetLength, 0);
    ZSTD_CCtx_setParameter(cctx, ZSTD_c_strategy, 0);

    U64 file_size = UTIL_FILESIZE_UNKNOWN;
    stat_t src_file_stat;
    if (UTIL_stat(src_file_path.c_str(), &src_file_stat)) {
      /* failure to stat at all is handled during opening */

      /* ensure src is not a directory */
      if (UTIL_isDirectoryStat(&src_file_stat)) {
        break;
      }
    }
    file_size = UTIL_getFileSizeStat(&src_file_stat);
    file_size = UTIL_getFileSize(src_file_path.c_str());

    // int dst_fd = fileno(dest_file);

    // U64 pledged_src_size = file_size;
    ZSTD_CCtx_setPledgedSrcSize(cctx, file_size);

    ZSTD_EndDirective directive = ZSTD_e_continue;
    U8 in[CHUNK];
    U8 out[CHUNK];

    U64 read_size = 0;
    U64 compressed_file_size = 0;
    bool compress_breaked = false;
    do {
      size_t still_to_flush = 0;
      int avail_in = (int)fread(in, 1, CHUNK, src_file);
      ZSTD_inBuffer in_buff;
      in_buff.src = in;
      in_buff.size = avail_in;
      in_buff.pos = 0;
      read_size += avail_in;
      if (read_size == file_size) {
        directive = ZSTD_e_end;
      }

      bool inner_loop_breaked = false;

      still_to_flush = 1;
      while ((in_buff.pos != in_buff.size) || (directive == ZSTD_e_end && still_to_flush != 0)) {
        size_t const old_i_pos = in_buff.pos;
        ZSTD_outBuffer out_buff = {out, CHUNK, 0};
        still_to_flush = ZSTD_compressStream2(cctx, &out_buff, &in_buff, directive);
        if (ZSTD_isError(still_to_flush)) {
          printf("Error: %lld\n", still_to_flush);
          inner_loop_breaked = true;
          break;
        }
        in_buff.src = (U8*)(in_buff.src) + (in_buff.pos - old_i_pos);

        if (out_buff.pos) {
          size_t used_buffer_size = out_buff.pos;
          size_t writted = fwrite(out, 1, used_buffer_size, dest_file);
          if (writted != used_buffer_size) {
            // error
            inner_loop_breaked = true;
            break;
          }
          if (ferror(dest_file)) {
            // error
            inner_loop_breaked = true;
            break;
          }
          compressed_file_size += out_buff.pos;
        }
      }
      if (inner_loop_breaked) {
        compress_breaked = true;
        break;
      }
    } while (directive != ZSTD_e_end);
    if (compress_breaked) {
      break;
    }
    if (directive != ZSTD_e_end) {
      break;
    }

    ret = kOkZstdError;
  } while (false);
  if (cctx) {
    ZSTD_freeCStream(cctx);
  }
  if (src_file) {
    fclose(src_file);
  }
  if (dest_file) {
    fclose(dest_file);
  }
  return ret;
}
ZSTD_WRAPPER_API ZstdErrorCode DecompressFile(const std::string& src_file_path, const std::string& dest_file_path) {
  FILE* src_file = nullptr;
  FILE* dest_file = nullptr;
  ZstdErrorCode ret = kUnknownZstdError;
  ZSTD_DStream* dctx = nullptr;
  do {
    src_file = fopen(src_file_path.c_str(), "rb");
    if (!src_file) {
      ret = kOpenSrcFileZstdError;
      break;
    }
    dest_file = fopen(dest_file_path.c_str(), "wb");
    if (!dest_file) {
      ret = kOpenDestFileZstdError;
      break;
    }

    // decompress
    dctx = ZSTD_createDStream();
    if (!dctx) {
      break;
    }

    /* dictionary */
    ZSTD_DCtx_reset(dctx, ZSTD_reset_session_only);

    if (UTIL_isDirectory(src_file_path.c_str())) {
      break;
    }

    U8 in[CHUNK];
    U8 out[CHUNK];
    bool is_finished = false;
    for (;;) {
      int avail_in = (int)fread(in, 1, CHUNK, src_file);
      ZSTD_inBuffer in_buff;
      in_buff.src = in;
      in_buff.size = avail_in;
      in_buff.pos = 0;
      if (avail_in > 0) {
        // ZSTD_DCtx_reset(dctx, ZSTD_reset_session_only);
        U64 frame_size = 0;
        while (true) {
          ZSTD_outBuffer out_buff = {out, CHUNK, 0};
          size_t const read_size_hint = ZSTD_decompressStream(dctx, &out_buff, &in_buff);
          if (ZSTD_isError(read_size_hint)) {
            break;
          }
          if (out_buff.pos) {
            size_t used_buffer_size = out_buff.pos;
            size_t writted = fwrite(out, 1, used_buffer_size, dest_file);
            if (writted != used_buffer_size) {
              break;
            }
            if (ferror(dest_file)) {
              break;
            }
          }
          frame_size += out_buff.pos;

          if (read_size_hint == 0) {
            is_finished = true;
            break; /* end of frame */
          }
          if (in_buff.pos == in_buff.size) {
            break;
          }
        }
      } else {
        break;
      }
      if (is_finished) {
        break;
      }
    }
    if (is_finished) {
      ret = kOkZstdError;
    }
  } while (false);
  if (dctx) {
    ZSTD_freeDStream(dctx);
  }
  if (src_file) {
    fclose(src_file);
  }
  if (dest_file) {
    fclose(dest_file);
  }
  return ret;
}

END_NAMESPACE_ZSTD_WRAPPER
