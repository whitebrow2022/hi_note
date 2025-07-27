#pragma once

#include "7z_detail/cpp/7zip/ICoder.h"
#include "7z_detail/cpp/7zip/common/method_id.h"

typedef void *(*CreateCodecP)();

struct CCodecInfo {
  CreateCodecP CreateDecoder;
  CreateCodecP CreateEncoder;
  CMethodId Id;
  const char *Name;
  UInt32 NumStreams;
  bool IsFilter;
};

struct CHasherInfo {
  IHasher *(*CreateHasher)();
  CMethodId Id;
  const char *Name;
  UInt32 DigestSize;
};
