#include "zip7_wrapper/zip7_lister.h"

//
#include "zip7_lister_impl.h"

BEGIN_NAMESPACE_ZIP7_WRAPPER

Zip7Lister::Zip7Lister() {}
Zip7Lister::~Zip7Lister() {}

bool Zip7Lister::ListArchive(const std::string& archive_path, Zip7ListCallback* callback) {
  archive_size_ = 0;
  bool ret = false;
  Zip7ListerImpl impl;
  impl.SetListCallback(callback);
  ret = impl.ListArchive(archive_path);
  archive_size_ = impl.GetArchiveSize();
  impl.SetListCallback(nullptr);
  return ret;
}
uint64_t Zip7Lister::GetArchiveSize() const { return archive_size_; }

END_NAMESPACE_ZIP7_WRAPPER
