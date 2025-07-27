#pragma once

#include "zip7_wrapper/zip7_lister.h"

//
#include "7z_detail/cpp/7zip/ui/common/archive_open_callback.h"

BEGIN_NAMESPACE_ZIP7_WRAPPER

class Zip7ListerImpl final : public IOpenCallbackUI {
 public:
  Zip7ListerImpl();
  virtual ~Zip7ListerImpl();

 public:
  void SetListCallback(Zip7ListCallback* callback) { list_callback_ = callback; }

  bool ListArchive(const std::string& archive_path);

  uint64_t GetArchiveSize() const { return archive_size_; }

 private:
  Z7_IFACE_IMP(IOpenCallbackUI)

 private:
  void Init();
  HRESULT CheckBreak2() const;

 private:
  Zip7ListCallback* list_callback_{nullptr};
  uint64_t total_bytes_{0};
  uint64_t archive_size_{0};
  std::string err_msg_;
  std::string archive_path_;

 private:
#ifndef Z7_NO_CRYPTO
  bool PasswordIsDefined;
  UString Password;
#endif
  bool MultiArcMode;
};

END_NAMESPACE_ZIP7_WRAPPER
