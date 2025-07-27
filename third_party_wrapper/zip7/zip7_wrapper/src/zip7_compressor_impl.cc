#include "zip7_compressor_impl.h"

//
#include "7z_detail/cpp/common/int_to_string.h"
#include "7z_detail/cpp/common/utf_convert.h"
#include "7z_detail/cpp/windows/error_msg.h"
#include "7z_detail/cpp/windows/file_name.h"

//
#include "7z_detail/cpp/7zip/ui/common/archive_command_line.h"
#include "7z_detail/cpp/7zip/ui/common/exit_code.h"

#ifndef Z7_ST
#include "7z_detail/cpp/windows/synchronization.h"
#endif

//
#include "detail/impl_helper.h"

//
#include "log/logger.h"

#ifndef Z7_EXTRACT_ONLY
#define kDefaultSfxModule "7zCon.sfx"
#endif

using namespace NWindows;

BEGIN_NAMESPACE_ZIP7_WRAPPER

namespace {
#ifndef Z7_ST
NSynchronization::CCriticalSection g_CriticalSection;
#define MT_LOCK NSynchronization::CCriticalSectionLock lock(g_CriticalSection);
#else
#define MT_LOCK
#endif
}  // namespace

namespace {
constexpr const char *const k_StdOut_ArcName = "StdOut";

void PrintToDoStat(const CDirItemsStat2 &stat, const char *name) {
  AString s;
  Print_DirItemsStat2(s, stat);
  LOG_TRACE() << name << ": " << s;
}
}  // namespace

HRESULT ZipCompressorImpl::CheckBreak2() const {
  if (progress_callback_) {
    if (progress_callback_->OnCheckBreak()) {
      return E_ABORT;
    }
  }
  return S_OK;
}

void ZipCompressorImpl::CommonError(const FString &path, DWORD systemError, bool isWarning) {
  {
    LOG_INFO() << (isWarning ? kWarning : kError) << NError::MyFormatMessage(systemError) << " " << path;
  }
}

HRESULT ZipCompressorImpl::ScanError_Base(const FString &path, DWORD systemError) {
  MT_LOCK

  ScanErrors.AddError(path, systemError);
  CommonError(path, systemError, true);

  return S_OK;
}

HRESULT ZipCompressorImpl::OpenFileError_Base(const FString &path, DWORD systemError) {
  MT_LOCK
  FailedFiles.AddError(path, systemError);
  NumNonOpenFiles++;
  CommonError(path, systemError, true);
  return S_FALSE;
}

HRESULT ZipCompressorImpl::ReadingFileError_Base(const FString &path, DWORD systemError) {
  MT_LOCK
  CommonError(path, systemError, false);
  return HRESULT_FROM_WIN32(systemError);
}

HRESULT ZipCompressorImpl::PrintProgress(const wchar_t *name, bool isDir, const char *command, bool showInLog) {
  MT_LOCK

  bool show2 = (showInLog);

  if (show2) {
    _tempA = command;
    if (name) _tempA.Add_Space();
    LOG_TRACE() << _tempA;

    _tempU.Empty();
    if (name) {
      _tempU = name;
      if (isDir) NWindows::NFile::NName::NormalizeDirPathPrefix(_tempU);
      Normalize_UString_Path(_tempU);
    }
    LOG_TRACE() << _tempU;
  }

  {
    if (PercentsNameLevel >= 1) {
      if (PercentsNameLevel > 1 || !show2) {
        LOG_TRACE() << command << " " << (name ? std::wstring(name) : std::wstring());
      }
    }
  }

  return CheckBreak2();
}

HRESULT ZipCompressorImpl::OpenResult(const CCodecs *codecs, const CArchiveLink &arcLink, const wchar_t *name,
                                      HRESULT result) {
  FOR_VECTOR(level, arcLink.Arcs) {
    const CArc &arc = arcLink.Arcs[level];
    const CArcErrorInfo &er = arc.ErrorInfo;

    UInt32 errorFlags = er.GetErrorFlags();

    if (errorFlags != 0 || !er.ErrorMessage.IsEmpty()) {
      {
        if (level != 0) {
          LOG_TRACE() << arc.Path;
        }
      }

      if (errorFlags != 0) {
        PrintErrorFlags("ERRORS:", errorFlags);
      }

      if (!er.ErrorMessage.IsEmpty()) {
        LOG_TRACE() << "ERRORS:" << er.ErrorMessage;
      }
    }

    UInt32 warningFlags = er.GetWarningFlags();

    if (warningFlags != 0 || !er.WarningMessage.IsEmpty()) {
      {
        if (level != 0) {
          LOG_TRACE() << arc.Path;
        }
      }

      if (warningFlags != 0) {
        PrintErrorFlags("WARNINGS:", warningFlags);
      }

      if (!er.WarningMessage.IsEmpty()) {
        LOG_TRACE() << "WARNINGS:" << er.WarningMessage;
      }
    }

    if (er.ErrorFormatIndex >= 0) {
      {
        Print_ErrorFormatIndex_Warning(codecs, arc);
      }
    }
  }

  if (result == S_OK) {
    {
      RINOK(Print_OpenArchive_Props(codecs, arcLink))
    }
  } else {
    {
      LOG_TRACE() << kError << (name ? std::wstring(name) : std::wstring());
      HRESULT res = Print_OpenArchive_Error(codecs, arcLink);
      RINOK(res)
    }
  }

  return S_OK;
}

HRESULT ZipCompressorImpl::StartScanning() {
  LOG_TRACE() << kScanningMessage;
  return S_OK;
}

HRESULT ZipCompressorImpl::ScanProgress(const CDirItemsStat &st, const FString &path, bool /* isDir */) {
  {
    file_count_ = st.NumDirs + st.NumFiles + st.NumAltStreams;
    completed_bytes_ = st.GetTotalBytes();
    LOG_TRACE() << "file count: " << file_count_ << ", completed_bytes: " << completed_bytes_
                << ", file name: " << path;
  }

  return CheckBreak();
}

HRESULT ZipCompressorImpl::ScanError(const FString &path, DWORD systemError) {
  return ScanError_Base(path, systemError);
}

HRESULT ZipCompressorImpl::FinishScanning(const CDirItemsStat &st) {
  {
    AString s;
    Print_DirItemsStat(s, st);
    LOG_TRACE() << s;
  }
  return S_OK;
}

HRESULT ZipCompressorImpl::StartOpenArchive(const wchar_t *name) {
  {
    LOG_TRACE() << kOpenArchiveMessage;
    std::string str_name;
    if (name) {
      str_name = StringUtil::Utf16ToUtf8(name);
    } else {
      str_name = k_StdOut_ArcName;
    }
    LOG_TRACE() << kOpenArchiveMessage << str_name;
  }
  return S_OK;
}

HRESULT ZipCompressorImpl::StartArchive(const wchar_t *name, bool updating) {
  NumNonOpenFiles = 0;

  {
    std::string str_name;
    if (name) {
      str_name = StringUtil::Utf16ToUtf8(name);
    } else {
      str_name = k_StdOut_ArcName;
    }
    LOG_TRACE() << (updating ? kUpdatingArchiveMessage : kCreatingArchiveMessage) << str_name
                << ", total archive bytes: " << total_archive_bytes_;
  }
  return S_OK;
}

HRESULT ZipCompressorImpl::FinishArchive(const CFinishArchiveStat &st) {
  LOG_TRACE() << current_archive_path_ << ", total archive bytes : " << total_archive_bytes_;
  {
    AString s;
    PrintPropPair(s, "Files read from disk", file_count_ - NumNonOpenFiles);
    s.Add_LF();
    s += "Archive size: ";
    PrintSize_bytes_Smart(s, st.OutArcFileSize);
    s.Add_LF();
    if (st.IsMultiVolMode) {
      s += "Volumes: ";
      s.Add_UInt32(st.NumVolumes);
      s.Add_LF();
    }
    LOG_TRACE() << s;
  }

  return S_OK;
}

HRESULT ZipCompressorImpl::WriteSfx(const wchar_t *name, UInt64 size) {
  {
    AString s(" : ");
    PrintSize_bytes_Smart(s, size);
    LOG_TRACE() << "Write SFX: " << (name ? std::wstring(name) : L"") << " " << s;
  }
  return S_OK;
}

HRESULT ZipCompressorImpl::MoveArc_UpdateStatus() {
  {
    AString s("command");
    s = " : ";
    s.Add_UInt64(_arcMoving_percents);
    s.Add_Char('%');
    const bool totalDefined = (_arcMoving_total != 0 && _arcMoving_total != (UInt64)(Int64)-1);
    if (_arcMoving_current != 0 || totalDefined) {
      s += " : ";
      s.Add_UInt64(_arcMoving_current >> 20);
      s += " MiB";
    }
    if (totalDefined) {
      s += " / ";
      s.Add_UInt64((_arcMoving_total + ((1 << 20) - 1)) >> 20);
      s += " MiB";
    }
    s += " : temporary archive moving ...";
    LOG_TRACE() << s;
  }
  return CheckBreak();
}

HRESULT ZipCompressorImpl::MoveArc_Start(const wchar_t *srcTempPath, const wchar_t *destFinalPath, UInt64 size,
                                         Int32 updateMode) {
  UNUSED_VAR(srcTempPath)
  UNUSED_VAR(destFinalPath)

  _arcMoving_updateMode = updateMode;
  _arcMoving_total = size;
  _arcMoving_current = 0;
  _arcMoving_percents = 0;
  return MoveArc_UpdateStatus();
}

HRESULT ZipCompressorImpl::MoveArc_Progress(UInt64 totalSize, UInt64 currentSize) {
  UInt64 percents = 0;
  if (totalSize != 0) {
    if (totalSize < ((UInt64)1 << 57))
      percents = currentSize * 100 / totalSize;
    else
      percents = currentSize / (totalSize / 100);
  }

  if (percents == _arcMoving_percents) return CheckBreak();
  _arcMoving_current = currentSize;
  _arcMoving_total = totalSize;
  _arcMoving_percents = percents;
  return MoveArc_UpdateStatus();
}

HRESULT ZipCompressorImpl::MoveArc_Finish() {
  LOG_TRACE() << "";
  return CheckBreak();
}

HRESULT ZipCompressorImpl::DeletingAfterArchiving(const FString &path, bool /* isDir */) {
  if (!DeleteMessageWasShown) {
    DeleteMessageWasShown = true;
  } else {
  }

  {
    LOG_TRACE() << "Removing " << path;
  }

  return S_OK;
}

HRESULT ZipCompressorImpl::FinishDeletingAfterArchiving() {
  LOG_TRACE() << "";
  return S_OK;
}

HRESULT ZipCompressorImpl::CheckBreak() { return CheckBreak2(); }

HRESULT ZipCompressorImpl::SetNumItems(const CArcToDoStat &stat) {
  {
    if (!stat.DeleteData.IsEmpty()) {
      PrintToDoStat(stat.DeleteData, "Delete data from archive");
    }
    if (!stat.OldData.IsEmpty()) PrintToDoStat(stat.OldData, "Keep old data in archive");
    // if (!stat.NewData.IsEmpty())
    {
      PrintToDoStat(stat.NewData, "Add new data to archive");
    }
  }
  return S_OK;
}

HRESULT ZipCompressorImpl::SetTotal(UInt64 size) {
  MT_LOCK { total_bytes_ = size; }
  LOG_TRACE() << "total bytes: " << total_bytes_;
  if (progress_callback_) {
    progress_callback_->OnStartWithTotal(current_archive_path_, total_bytes_);
  }
  return S_OK;
}

HRESULT ZipCompressorImpl::SetCompleted(const UInt64 *completeValue) {
  MT_LOCK
  if (completeValue) {
    {
      uint64_t last_completed_bytes_ = completed_bytes_;
      completed_bytes_ = *completeValue;
      if (last_completed_bytes_ != completed_bytes_) {
        LOG_TRACE() << " total bytes: " << total_bytes_ << ", completed bytes: " << completed_bytes_;
        if (progress_callback_) {
          if (progress_callback_) {
            progress_callback_->OnProgress(current_archive_path_, completed_bytes_, total_bytes_);
          }
        }
      }
    }
  }
  return CheckBreak2();
}

HRESULT ZipCompressorImpl::SetRatioInfo(const UInt64 * /* inSize */, const UInt64 * /* outSize */) {
  return CheckBreak2();
}

HRESULT ZipCompressorImpl::GetStream(const wchar_t *name, bool isDir, bool isAnti, UInt32 mode) {
  if (!name || name[0] == 0) {
    name = kEmptyFileAlias;
  }

  current_name_ = StringUtil::Utf16ToUtf8((const wchar_t *)name);

  unsigned requiredLevel = 1;

  const char *s;
  if (mode == NUpdateNotifyOp::kAdd || mode == NUpdateNotifyOp::kUpdate) {
    if (isAnti)
      s = "Anti";
    else if (mode == NUpdateNotifyOp::kAdd)
      s = "+";
    else
      s = "U";
  } else {
    requiredLevel = 3;
    if (mode == NUpdateNotifyOp::kAnalyze)
      s = "A";
    else
      s = "Reading";
  }

  return PrintProgress(name, isDir, s, LogLevel >= requiredLevel);
}

HRESULT ZipCompressorImpl::OpenFileError(const FString &path, DWORD systemError) {
  return OpenFileError_Base(path, systemError);
}

HRESULT ZipCompressorImpl::ReadingFileError(const FString &path, DWORD systemError) {
  return ReadingFileError_Base(path, systemError);
}

HRESULT ZipCompressorImpl::SetOperationResult(Int32 /* opRes */) {
  MT_LOCK
  // file_count_++;

  if (progress_callback_) {
    progress_callback_->OnFileDone(current_archive_path_, current_name_, completed_bytes_);
  }

  return S_OK;
}

HRESULT ZipCompressorImpl::ReportExtractResult(Int32 opRes, Int32 isEncrypted, const wchar_t *name) {
  if (opRes != NArchive::NExtract::NOperationResult::kOK) {
    {
      AString s;
      SetExtractErrorMessage(opRes, isEncrypted, s);
      LOG_TRACE() << s << " : " << (name ? std::wstring(name) : L"");
    }
    return S_OK;
  }
  return S_OK;
}

HRESULT ZipCompressorImpl::ReportUpdateOperation(UInt32 op, const wchar_t *name, bool isDir) {
  // if (StdOutMode) return S_OK;

  char temp[16];
  const char *s;

  unsigned requiredLevel = 1;

  switch (op) {
    case NUpdateNotifyOp::kAdd:
      s = "+";
      break;
    case NUpdateNotifyOp::kUpdate:
      s = "U";
      break;
    case NUpdateNotifyOp::kAnalyze:
      s = "A";
      requiredLevel = 3;
      break;
    case NUpdateNotifyOp::kReplicate:
      s = "=";
      requiredLevel = 3;
      break;
    case NUpdateNotifyOp::kRepack:
      s = "R";
      requiredLevel = 2;
      break;
    case NUpdateNotifyOp::kSkip:
      s = ".";
      requiredLevel = 2;
      break;
    case NUpdateNotifyOp::kDelete:
      s = "D";
      requiredLevel = 3;
      break;
    case NUpdateNotifyOp::kHeader:
      s = "Header creation";
      requiredLevel = 100;
      break;
    case NUpdateNotifyOp::kInFileChanged:
      s = "Size of input file was changed:";
      requiredLevel = 10;
      break;
    // case NUpdateNotifyOp::kOpFinished:  s = "Finished"; requiredLevel = 100; break;
    default: {
      temp[0] = 'o';
      temp[1] = 'p';
      ConvertUInt64ToString(op, temp + 2);
      s = temp;
    }
  }

  return PrintProgress(name, isDir, s, LogLevel >= requiredLevel);
}

HRESULT ZipCompressorImpl::CryptoGetTextPassword2(Int32 *passwordIsDefined, BSTR *password) {
  COM_TRY_BEGIN

  *password = NULL;

#ifdef Z7_NO_CRYPTO

  *passwordIsDefined = false;
  return S_OK;

#else

  if (!password_is_defined_) {
    {
      // RINOK(GetPassword_HRESULT(_so, Password))
      password_is_defined_ = true;
    }
  }
  *passwordIsDefined = BoolToInt(password_is_defined_);
  return StringToBstr(password_, password);

#endif

  COM_TRY_END
}

HRESULT ZipCompressorImpl::CryptoGetTextPassword(BSTR *password) {
  COM_TRY_BEGIN

  *password = NULL;

#ifdef Z7_NO_CRYPTO

  return E_NOTIMPL;

#else

  if (!password_is_defined_) {
    {
      // RINOK(GetPassword_HRESULT(_so, Password))
      password_is_defined_ = true;
    }
  }
  return StringToBstr(password_, password);

#endif
  COM_TRY_END
}

HRESULT ZipCompressorImpl::ShowDeleteFile(const wchar_t *name, bool isDir) {
  if (LogLevel > 7) {
    if (!name || name[0] == 0) name = kEmptyFileAlias;
    return PrintProgress(name, isDir, "D", true);
  }
  return S_OK;
}

HRESULT ZipCompressorImpl::Open_CheckBreak() { return CheckBreak2(); }

HRESULT ZipCompressorImpl::Open_SetTotal(const UInt64 *files, const UInt64 *bytes) {
  if (!MultiArcMode) {
    if (files) {
      file_count_ = *files;
      total_files_defined_ = true;
    } else {
      total_files_defined_ = false;
    }

    if (bytes) {
      total_archive_bytes_ = *bytes;
    }
  }
  LOG_TRACE() << "total archive file count: " << file_count_ << ", total archive bytes: " << total_archive_bytes_;
  return CheckBreak2();
}

HRESULT ZipCompressorImpl::Open_SetCompleted(const UInt64 *files, const UInt64 *bytes) {
  if (!MultiArcMode) {
    if (files) {
      file_count_ = *files;
      if (total_files_defined_) {
        completed_bytes_ = *files;
      }
    }

    if (bytes) {
      if (!total_files_defined_) {
        completed_bytes_ = *bytes;
      }
    }
    LOG_TRACE() << "total archive file count: " << file_count_ << ", total archive bytes: " << total_archive_bytes_;
  }

  return CheckBreak2();
}

HRESULT ZipCompressorImpl::Open_Finished() {
  LOG_TRACE() << "total archive file count: " << file_count_ << ", total archive bytes: " << total_archive_bytes_;
  return S_OK;
}

#ifndef Z7_NO_CRYPTO

HRESULT ZipCompressorImpl::Open_CryptoGetTextPassword(BSTR *password) {
  *password = nullptr;
  RINOK(CheckBreak2())

  if (!password_is_defined_) {
    password_is_defined_ = true;
  }
  LOG_TRACE() << current_archive_path_ << " password " << password_;
  return StringToBstr(password_, password);
}
#endif

bool ZipCompressorImpl::CompressArchive(const std::string &src_dir, const std::string &dst_archive_path) {
  current_archive_path_ = dst_archive_path;
  LOG_INFO() << "compress " << src_dir << " to " << dst_archive_path;

  err_msg_ = "";

  UStringVector command_strings;
  // parse command line
  {
    std::vector<std::string> extract_utf8_arg_lists;
    extract_utf8_arg_lists.push_back("7z.exe");
    extract_utf8_arg_lists.push_back("a");

    extract_utf8_arg_lists.push_back("-aoa");
    extract_utf8_arg_lists.push_back("-bsp1");

    extract_utf8_arg_lists.push_back(dst_archive_path);
    std::string src_dir_arg;
    src_dir_arg = src_dir;
    src_dir_arg += "/*";
    extract_utf8_arg_lists.push_back(src_dir_arg);

    for (const std::string utf8_arg_str_param : extract_utf8_arg_lists) {
      AString utf8_arg_str(utf8_arg_str_param.c_str());
      UString utf16_arg_str;
      ConvertUTF8ToUnicode(utf8_arg_str, utf16_arg_str);
      command_strings.Add(utf16_arg_str);
    }
  }

  if (command_strings.Size() > 0) {
    command_strings.Delete(0);
  }

  if (command_strings.Size() == 0) {
    err_msg_ = "Not set archive input dir or output archive path";
    LOG_ERROR() << err_msg_;
    return false;
  }

  CArcCmdLineOptions options;

  CArcCmdLineParser parser;

  parser.Parse1(command_strings, options);

  parser.Parse2(options);

  CREATE_CODECS_OBJECT

  codecs->CaseSensitive_Change = options.CaseSensitive_Change;
  codecs->CaseSensitive = options.CaseSensitive;
  {
    HRESULT res = codecs->Load();
    if (res != S_OK) {
      err_msg_ = "Load codecs failed.";
      LOG_ERROR() << err_msg_;
      return false;
    }
  }

#if 0
  // maybe removed
  {
    Codecs_AddHashArcHandler(codecs);
#ifdef Z7_EXTERNAL_CODECS
    {
      external_codecs_ = &_externalCodecs;
      UString s;
      codecs->GetCodecsErrorMessage(s);
      if (!s.IsEmpty()) {
      }
    }
#endif
  }
#endif

  const bool is_extract_group_command = options.Command.IsFromExtractGroup();

  if (codecs->Formats.Size() == 0 && (options.Command.IsFromUpdateGroup())) {
#ifdef Z7_EXTERNAL_CODECS
    if (!codecs->MainDll_ErrorPath.IsEmpty()) {
      UString s("Can't load module: ");
      s += fs2us(codecs->MainDll_ErrorPath);

      AString utf8_str;
      ConvertUnicodeToUTF8(s, utf8_str);
      err_msg_ = utf8_str;
      LOG_ERROR() << err_msg_;
      return false;
    }
#endif
    err_msg_ = "No codec format";
    LOG_ERROR() << err_msg_;
    return false;
  }

  CObjectVector<COpenType> types;
  if (!ParseOpenTypes(*codecs, options.ArcType, types)) {
    err_msg_ = "Unsupported archive type";
    LOG_ERROR() << err_msg_;
    return false;
  }

  CIntVector excludedFormats;
  FOR_VECTOR(k, options.ExcludedArcTypes) {
    CIntVector tempIndices;
    if (!codecs->FindFormatForArchiveType(options.ExcludedArcTypes[k], tempIndices) || tempIndices.Size() != 1) {
      err_msg_ = "Unsupported archive type";
      LOG_ERROR() << err_msg_;
      return false;
    }

    excludedFormats.AddToUniqueSorted(tempIndices[0]);
    // excludedFormats.Sort();
  }

#ifdef Z7_EXTERNAL_CODECS
  if (is_extract_group_command || options.Command.IsFromUpdateGroup()) {
    HRESULT res = _externalCodecs.Load();
    if (res != S_OK) {
      err_msg_ = "Load external codecs failed.";
      LOG_ERROR() << err_msg_;
      return false;
    }
  }
#endif

  int retCode = NExitCode::kSuccess;
  HRESULT hresultMain = S_OK;

  if (options.Command.IsFromUpdateGroup()) {
#ifdef Z7_EXTRACT_ONLY
    throw "update commands are not implemented";
#else
    CUpdateOptions &uo = options.UpdateOptions;
    if (uo.SfxMode && uo.SfxModule.IsEmpty()) {
      uo.SfxModule = kDefaultSfxModule;
    }

#ifndef Z7_NO_CRYPTO
    bool passwordIsDefined = (options.PasswordEnabled && !options.Password.IsEmpty());
    password_is_defined_ = passwordIsDefined;
    password_ = options.Password;
#endif

    LogLevel = options.LogLevel;

    StdOutMode = uo.StdOutMode;
    Init();

    CUpdateErrorInfo errorInfo;

    hresultMain = UpdateArchive(codecs, types, options.ArchiveName, options.Censor, uo, errorInfo, this, this, true);

    retCode = WarningsCheck(hresultMain, errorInfo, true);
#endif
  }

  if (retCode != NExitCode::kSuccess) {
    return false;
  }

  if (progress_callback_) {
    progress_callback_->OnDone(current_archive_path_);
  }

  return true;
}

int ZipCompressorImpl::WarningsCheck(HRESULT result, const CUpdateErrorInfo &errorInfo, bool showHeaders) {
  int exitCode = NExitCode::kSuccess;

  if (ScanErrors.Paths.Size() != 0) {
    {
      LOG_TRACE() << "Scan WARNINGS for files and folders:";
      FOR_VECTOR(i, ScanErrors.Paths) {
        LOG_TRACE() << fs2us(ScanErrors.Paths[i]) << " : " << NError::MyFormatMessage(ScanErrors.Codes[i]);
      }
      LOG_TRACE() << "Scan WARNINGS: " << ScanErrors.Paths.Size();
    }
    exitCode = NExitCode::kWarning;
  }

  if (result != S_OK || errorInfo.ThereIsError()) {
    {
      UString message;
      if (!errorInfo.Message.IsEmpty()) {
        message += errorInfo.Message.Ptr();
        message.Add_LF();
      }
      {
        FOR_VECTOR(i, errorInfo.FileNames) {
          message += fs2us(errorInfo.FileNames[i]);
          message.Add_LF();
        }
      }
      if (errorInfo.SystemError != 0) {
        message += NError::MyFormatMessage(errorInfo.SystemError);
        message.Add_LF();
      }
      if (!message.IsEmpty()) {
        LOG_TRACE() << L"\nError:\n" << message;
      }
    }

    // we will work with (result) later
    // throw CSystemException(result);
    return NExitCode::kFatalError;
  }

  unsigned numErrors = FailedFiles.Paths.Size();
  if (numErrors == 0) {
    if (showHeaders)
      if (ScanErrors.Paths.Size() == 0) {
        LOG_INFO() << kEverythingIsOk;
      }
  } else {
    {
      LOG_TRACE() << "WARNINGS for files:";
      FOR_VECTOR(i, FailedFiles.Paths) {
        LOG_TRACE() << fs2us(FailedFiles.Paths[i]) << " : " << NError::MyFormatMessage(FailedFiles.Codes[i]);
      }
      LOG_TRACE() << "WARNING: Cannot open " << numErrors << " file";
    }
    exitCode = NExitCode::kWarning;
  }

  return exitCode;
}

END_NAMESPACE_ZIP7_WRAPPER
