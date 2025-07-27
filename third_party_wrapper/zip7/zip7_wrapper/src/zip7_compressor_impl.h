#pragma once

#include "zip7_wrapper/zip7_compressor.h"

//
#include <string>

//
#include "7z_detail/cpp/7zip/IPassword.h"
#include "7z_detail/cpp/7zip/archive/IArchive.h"

//
#include "7z_detail/cpp/7zip/ui/common/update.h"

//
#include "7z_detail/cpp/7zip/ui/common/archive_open_callback.h"

BEGIN_NAMESPACE_ZIP7_WRAPPER

struct CErrorPathCodes {
  FStringVector Paths;
  CRecordVector<DWORD> Codes;

  void AddError(const FString &path, DWORD systemError) {
    Paths.Add(path);
    Codes.Add(systemError);
  }
  void Clear() {
    Paths.Clear();
    Codes.Clear();
  }
};

class ZipCompressorImpl final : public IUpdateCallbackUI2, public IOpenCallbackUI {
 private:
  HRESULT CheckBreak2() const;

 private:
  void CommonError(const FString &path, DWORD systemError, bool isWarning);

 private:
  HRESULT ScanError_Base(const FString &path, DWORD systemError);
  HRESULT OpenFileError_Base(const FString &name, DWORD systemError);
  HRESULT ReadingFileError_Base(const FString &name, DWORD systemError);

 private:
  bool StdOutMode;
  unsigned PercentsNameLevel{1};
  unsigned LogLevel{0};

 private:
  AString _tempA;
  UString _tempU;

 private:
  CErrorPathCodes FailedFiles;
  CErrorPathCodes ScanErrors;
  UInt64 NumNonOpenFiles{0};

  void Init() { FailedFiles.Clear(); }

  HRESULT PrintProgress(const wchar_t *name, bool isDir, const char *command, bool showInLog);

 private:
  Z7_IFACE_IMP(IUpdateCallbackUI)
  Z7_IFACE_IMP(IDirItemsCallback)
  Z7_IFACE_IMP(IUpdateCallbackUI2)
  Z7_IFACE_IMP(IOpenCallbackUI)

  HRESULT MoveArc_UpdateStatus();

  UInt64 _arcMoving_total;
  UInt64 _arcMoving_current;
  UInt64 _arcMoving_percents;
  Int32 _arcMoving_updateMode;

 public:
  bool DeleteMessageWasShown;

  ZipCompressorImpl()
      : _arcMoving_total(0),
        _arcMoving_current(0),
        _arcMoving_percents(0),
        _arcMoving_updateMode(0),
        DeleteMessageWasShown(false)
#ifndef Z7_NO_CRYPTO
        ,
        password_is_defined_(false)
#endif
  {
  }

 public:
  void SetProgressCallback(Zip7ProgressCallback *callback) { progress_callback_ = callback; }

 public:
  bool CompressArchive(const std::string &src_dir, const std::string &dst_archive_path);

 private:
  int WarningsCheck(HRESULT result, const CUpdateErrorInfo &errorInfo, bool showHeaders);

 private:
  Zip7ProgressCallback *progress_callback_{nullptr};
  std::string err_msg_;
  uint64_t total_archive_bytes_{0};
  uint64_t total_bytes_{0};
  uint64_t completed_bytes_;
  uint64_t file_count_{0};
  bool total_files_defined_{false};
  bool MultiArcMode{false};
#ifndef Z7_NO_CRYPTO
  bool password_is_defined_{false};
  UString password_;  // set by caller
#endif
  std::string current_archive_path_;
  std::string current_name_;
};

END_NAMESPACE_ZIP7_WRAPPER
