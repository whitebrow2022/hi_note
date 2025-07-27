#pragma once

#include "zip7_wrapper/zip7_extractor.h"

//
#include <string>

//
#include "7z_detail/cpp/7zip/IPassword.h"
#include "7z_detail/cpp/7zip/archive/IArchive.h"

//
#include "7z_detail/cpp/7zip/ui/common/archive_extract_callback.h"

//
#include "7z_detail/cpp/7zip/ui/common/archive_open_callback.h"

BEGIN_NAMESPACE_ZIP7_WRAPPER

class Zip7ExtractorImpl final : public IFolderArchiveExtractCallback,
                                public IExtractCallbackUI,
                                public IFolderArchiveExtractCallback2,
#ifndef Z7_NO_CRYPTO
                                public ICryptoGetTextPassword,
#endif
#ifndef Z7_SFX
                                public IArchiveRequestMemoryUseCallback,
#endif

                                public IOpenCallbackUI,
                                public CMyUnknownImp {
 private:
  HRESULT CheckBreak2() const;

 private:
  Z7_COM_QI_BEGIN2(IFolderArchiveExtractCallback)
  Z7_COM_QI_ENTRY(IFolderArchiveExtractCallback2)
#ifndef Z7_NO_CRYPTO
  Z7_COM_QI_ENTRY(ICryptoGetTextPassword)
#endif
#ifndef Z7_SFX
  Z7_COM_QI_ENTRY(IArchiveRequestMemoryUseCallback)
#endif

  Z7_COM_QI_END
  Z7_COM_ADDREF_RELEASE

  Z7_IFACE_COM7_IMP(IProgress)
  Z7_IFACE_COM7_IMP(IFolderArchiveExtractCallback)
  Z7_IFACE_IMP(IExtractCallbackUI)
  Z7_IFACE_COM7_IMP(IFolderArchiveExtractCallback2)
#ifndef Z7_NO_CRYPTO
  Z7_IFACE_COM7_IMP(ICryptoGetTextPassword)
#endif
#ifndef Z7_SFX
  Z7_IFACE_COM7_IMP(IArchiveRequestMemoryUseCallback)
#endif

  Z7_IFACE_IMP(IOpenCallbackUI)

 public:
  Zip7ExtractorImpl();
  ~Zip7ExtractorImpl();

 public:
  void SetProgressCallback(Zip7ProgressCallback* callback) { progress_callback_ = callback; }

 public:
  void Init();

 public:
  bool ExtractArchive(const std::string& archive_path, const std::string& archive_dir);
  EZip7ErrorCode GetErrorInfo(std::string& err_msg) const;

 private:
  Zip7ProgressCallback* progress_callback_{nullptr};
  std::string err_msg_;
  EZip7ErrorCode err_code_;
  bool need_exit_because_of_err_{false};

  uint64_t total_bytes_{0};
  uint64_t completed_bytes_{0};
  uint64_t file_count_{0};
  bool total_files_defined_{false};
  bool MultiArcMode{false};
#ifndef Z7_NO_CRYPTO
  bool password_is_defined_{false};
  UString password_;  // set by caller
#endif

  bool need_write_archive_path_{false};
  bool ThereIsError_in_Current;
  bool ThereIsWarning_in_Current;
  UString current_archive_path_;
  UString current_name_;
  std::string current_name_tag_;

  UInt64 NumTryArcs;
  UInt64 NumOkArcs;
  UInt64 NumCantOpenArcs;
  UInt64 NumArcsWithError;
  UInt64 NumArcsWithWarnings;

  UInt64 NumOpenArcErrors;
  UInt64 NumOpenArcWarnings;

  uint64_t num_file_errors_;
  uint64_t num_file_errors_in_current_;
};

END_NAMESPACE_ZIP7_WRAPPER
