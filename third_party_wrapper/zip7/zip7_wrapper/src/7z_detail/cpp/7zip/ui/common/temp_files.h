#pragma once

#include "7z_detail/cpp/common/my_string.h"

class CTempFiles {
  void Clear();

 public:
  FStringVector Paths;
  bool NeedDeleteFiles;

  CTempFiles() : NeedDeleteFiles(true) {}
  ~CTempFiles() { Clear(); }
};
