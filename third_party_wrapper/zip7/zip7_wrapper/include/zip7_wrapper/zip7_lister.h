#pragma once

#include "zip7_wrapper/zip7_wrapper_export.h"

//
#include "zip7_wrapper/zip7_define.h"
#include "zip7_wrapper/zip7_list_callback.h"

BEGIN_NAMESPACE_ZIP7_WRAPPER

class ZIP7_WRAPPER_API Zip7Lister {
 public:
  Zip7Lister();
  ~Zip7Lister();

 public:
  bool ListArchive(const std::string& archive_path, Zip7ListCallback* callback = nullptr);
  uint64_t GetArchiveSize() const;

 private:
  uint64_t archive_size_{0};
};

END_NAMESPACE_ZIP7_WRAPPER
