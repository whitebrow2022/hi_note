#pragma once

#include "zip7_wrapper/zip7_compressor.h"

//
#include "zip7_compressor_impl.h"

//

BEGIN_NAMESPACE_ZIP7_WRAPPER

ZipCompressor::ZipCompressor() {}
ZipCompressor::~ZipCompressor() {}

bool ZipCompressor::CompressArchive(const std::string& src_dir, const std::string& dst_archive_path,
                                    Zip7ProgressCallback* callback) {
  bool ret = false;
  ZipCompressorImpl impl;
  impl.SetProgressCallback(callback);
  ret = impl.CompressArchive(src_dir, dst_archive_path);
  impl.SetProgressCallback(nullptr);
  return ret;
}

END_NAMESPACE_ZIP7_WRAPPER
