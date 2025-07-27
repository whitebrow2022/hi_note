#include "zip7_extractor_impl.h"

#include <string>
#include <vector>

#include "7z_detail/c/7z_types.h"
//
#include "7z_detail/cpp/7zip/ui/common/archive_command_line.h"
#include "7z_detail/cpp/7zip/ui/common/exit_code.h"
#include "7z_detail/cpp/common/my_string.h"
#include "7z_detail/cpp/common/utf_convert.h"
//
#include "7z_detail/cpp/common/int_to_string.h"
#include "7z_detail/cpp/common/wildcard.h"

//
#include "7z_detail/cpp/windows/error_msg.h"
#include "7z_detail/cpp/windows/file_dir.h"
#include "7z_detail/cpp/windows/file_find.h"
#include "7z_detail/cpp/windows/prop_variant_conv.h"
#include "7z_detail/cpp/windows/time_utils.h"

#ifndef Z7_ST
#include "7z_detail/cpp/windows/synchronization.h"
#endif

#include "7z_detail/cpp/7zip/ui/common/prop_id_utils.h"
#include "7z_detail/cpp/windows/prop_variant.h"

//
#include "detail/extract.h"
#include "detail/impl_helper.h"

//
#include "log/logger.h"

using namespace NWindows;
using namespace NFile;
using namespace NCOM;

namespace {
#ifndef Z7_ST
NSynchronization::CCriticalSection g_CriticalSection;
#define MT_LOCK NSynchronization::CCriticalSectionLock lock(g_CriticalSection);
#else
#define MT_LOCK
#endif
}  // namespace

BEGIN_NAMESPACE_ZIP7_WRAPPER

HRESULT Zip7ExtractorImpl::CheckBreak2() const {
  if (progress_callback_) {
    if (progress_callback_->OnCheckBreak()) {
      return E_ABORT;
    }
  }
  if (need_exit_because_of_err_) {
    return E_FAIL;
  }
  return S_OK;
}

Z7_COM7F_IMF(Zip7ExtractorImpl::SetTotal(UInt64 size)) {
  MT_LOCK

  total_bytes_ = size;
  LOG_TRACE() << "total bytes: " << total_bytes_;

  return CheckBreak2();
}

Z7_COM7F_IMF(Zip7ExtractorImpl::SetCompleted(const UInt64 *completeValue)) {
  MT_LOCK

  uint64_t last_completed_bytes_ = completed_bytes_;
  if (completeValue) {
    completed_bytes_ = *completeValue;
  }

  if (last_completed_bytes_ != completed_bytes_) {
    if (progress_callback_) {
      progress_callback_->OnProgress(StringUtil::Utf16ToUtf8((const wchar_t *)current_archive_path_), completed_bytes_,
                                     total_bytes_);
    }

    LOG_TRACE() << current_name_tag_ << current_name_ << ", complete bytes: " << completed_bytes_
                << ", total bytes: " << total_bytes_;
  }

  return CheckBreak2();
}

Z7_COM7F_IMF(Zip7ExtractorImpl::AskOverwrite(const wchar_t *existName, const FILETIME *existTime,
                                             const UInt64 *existSize, const wchar_t *newName, const FILETIME *newTime,
                                             const UInt64 *newSize, Int32 *answer)) {
  MT_LOCK

  RINOK(CheckBreak2())

  *answer = NOverwriteAnswer::kNo;

  std::wstring existNameWStr;
  if (existName) {
    existNameWStr = std::wstring(existName);
  }
  std::wstring newNameWStr;
  if (newName) {
    newNameWStr = std::wstring(newName);
  }

  if (existTime && newTime) {
    LOG_TRACE() << "Would you like to replace the existing file (name: " << existNameWStr
                << ", FILETIME: " << *existTime << ", size: " << (existSize ? existSize : 0)
                << ") with the file from archive (name: " << newNameWStr << ", FILETIME: " << *newTime
                << ", size: " << (newSize ? newSize : 0) << ")";
  } else {
    LOG_TRACE() << "Would you like to replace the existing file (name: " << existNameWStr << ", FILETIME: " << ""
                << ", size: " << (existSize ? existSize : 0) << ") with the file from archive (name: " << newNameWStr
                << ", FILETIME: " << "" << ", size: " << (newSize ? newSize : 0) << ")";
  }

  return CheckBreak2();
}

Z7_COM7F_IMF(Zip7ExtractorImpl::PrepareOperation(const wchar_t *name, Int32 isFolder, Int32 askExtractMode,
                                                 const UInt64 *position)) {
  MT_LOCK

  current_name_ = name;
  current_name_tag_ = "[file]";
  if (isFolder) {
    current_name_tag_ = "[folder]";
  }

  const char *s;
  unsigned requiredLevel = 1;

  switch (askExtractMode) {
    case NArchive::NExtract::NAskMode::kExtract:
      s = kExtractString;
      break;
    case NArchive::NExtract::NAskMode::kTest:
      s = kTestString;
      break;
    case NArchive::NExtract::NAskMode::kSkip:
      s = kSkipString;
      requiredLevel = 2;
      break;
    case NArchive::NExtract::NAskMode::kReadExternal:
      s = kReadString;
      requiredLevel = 0;
      break;
    default:
      s = "???";
      requiredLevel = 2;
  }

  {
    UInt64 pos = 0;
    if (position) {
      pos = *position;
    }
    LOG_TRACE() << s << current_name_tag_ << current_name_ << " <" << pos << ">";
  }

  return CheckBreak2();
}

Z7_COM7F_IMF(Zip7ExtractorImpl::MessageError(const wchar_t *message, int err_code)) {
  MT_LOCK

  err_code_ = static_cast<EZip7ErrorCode>(err_code);
  err_msg_ = StringUtil::Utf16ToUtf8(message);

  RINOK(CheckBreak2())

  num_file_errors_in_current_++;
  num_file_errors_++;
  need_exit_because_of_err_ = true;

  LOG_WARN() << kError << (message ? std::wstring(message) : L"");

  return CheckBreak2();
}

Z7_COM7F_IMF(Zip7ExtractorImpl::SetOperationResult(Int32 opRes, Int32 encrypted)) {
  MT_LOCK

  //
  if (progress_callback_) {
    progress_callback_->OnFileDone(StringUtil::Utf16ToUtf8((const wchar_t *)current_archive_path_),
                                   StringUtil::Utf16ToUtf8((const wchar_t *)current_name_), completed_bytes_);
  }
  LOG_TRACE() << current_name_tag_ << current_name_ << ", complete bytes: " << completed_bytes_
              << ", total bytes: " << total_bytes_;

  if (opRes == NArchive::NExtract::NOperationResult::kOK) {
  } else {
    num_file_errors_in_current_++;
    num_file_errors_++;

    AString astr;
    err_code_ = SetExtractErrorMessage(opRes, encrypted, astr);
    err_msg_ = (const char *)astr;
    need_exit_because_of_err_ = true;
  }

  return CheckBreak2();
}

Z7_COM7F_IMF(Zip7ExtractorImpl::ReportExtractResult(Int32 opRes, Int32 encrypted, const wchar_t *name)) {
  if (opRes != NArchive::NExtract::NOperationResult::kOK) {
    if (name) {
      LOG_WARN() << current_name_ << " to " << std::wstring(name);
      current_name_ = name;
    } else {
      LOG_WARN() << current_name_ << " to " << "nullptr name";
      current_name_ = "";
    }
    return SetOperationResult(opRes, encrypted);
  }

  return CheckBreak2();
}

#ifndef Z7_NO_CRYPTO

HRESULT Zip7ExtractorImpl::SetPassword(const UString &password) {
  password_is_defined_ = true;
  password_ = password;
  return S_OK;
}

Z7_COM7F_IMF(Zip7ExtractorImpl::CryptoGetTextPassword(BSTR *password)) {
  COM_TRY_BEGIN
  MT_LOCK
  return Open_CryptoGetTextPassword(password);
  COM_TRY_END
}

#endif

#ifndef Z7_SFX

Z7_COM7F_IMF(Zip7ExtractorImpl::RequestMemoryUse(UInt32 flags, UInt32 /* indexType */, UInt32 /* index */,
                                                 const wchar_t *path, UInt64 requiredSize, UInt64 *allowedSize,
                                                 UInt32 *answerFlags)) {
  if ((flags & NRequestMemoryUseFlags::k_IsReport) == 0 && requiredSize <= *allowedSize) {
  } else {
    if ((flags & NRequestMemoryUseFlags::k_NoErrorMessage) == 0) {
      const UInt64 num_GB_allowed = (*allowedSize + ((1u << 30) - 1)) >> 30;
      const UInt64 num_GB_required = (requiredSize + ((1u << 30) - 1)) >> 30;
      if (need_write_archive_path_) {
        LOG_TRACE() << "Archive: " << current_archive_path_;
        need_write_archive_path_ = false;
      }
      if (path) {
        LOG_TRACE() << "File: " << std::wstring(path);
      }
      LOG_INFO() << "The extraction operation requires big amount memory (RAM):"
                 << "  " << num_GB_required << " GB : required memory usage size"
                 << "  " << num_GB_allowed << " GB : allowed memory usage limit"
                 << "  Use -smemx{size}g switch to set allowed memory usage limit for extraction.";
      LOG_INFO() << "ERROR: Memory usage limit was exceeded.";
      const char *m = NULL;
      // if (indexType == NArchive::NEventIndexType::kNoIndex)
      if ((flags & NRequestMemoryUseFlags::k_SkipArc_IsExpected) || (flags & NRequestMemoryUseFlags::k_Report_SkipArc))
        m = "Archive unpacking was skipped.";
      if (m) {
        LOG_INFO() << "m: " << m;
      }
    }

    if ((flags & NRequestMemoryUseFlags::k_IsReport) == 0) {
      // default answer can be k_Allow, if limit was not forced,
      // so we change answer to non-allowed here.
      *answerFlags = NRequestMemoryAnswerFlags::k_Limit_Exceeded;
      if (flags & NRequestMemoryUseFlags::k_SkipArc_IsExpected) {
        *answerFlags |= NRequestMemoryAnswerFlags::k_SkipArc;
      }
    }
  }
  return CheckBreak2();
}

#endif

HRESULT Zip7ExtractorImpl::BeforeOpen(const wchar_t *name, bool testMode) {
  current_archive_path_ = name;
  need_write_archive_path_ = true;

  RINOK(CheckBreak2())

  NumTryArcs++;
  ThereIsError_in_Current = false;
  ThereIsWarning_in_Current = false;
  num_file_errors_in_current_ = 0;

  LOG_TRACE() << (testMode ? kTesting : kExtracting) << "[archive][" << NumTryArcs << "]" << current_archive_path_;

  return S_OK;
}

HRESULT Zip7ExtractorImpl::OpenResult(const CCodecs *codecs, const CArchiveLink &arcLink, const wchar_t *name,
                                      HRESULT result) {
  LOG_TRACE() << "[archive][" << NumTryArcs << "]" << current_archive_path_;

  if (current_archive_path_ != name) {
    LOG_WARN() << "[archive][" << NumTryArcs << "]" << current_archive_path_ << " change to " << std::wstring(name);
  }

  current_archive_path_ = name;
  need_write_archive_path_ = true;

  FOR_VECTOR(level, arcLink.Arcs) {
    const CArc &arc = arcLink.Arcs[level];
    const CArcErrorInfo &er = arc.ErrorInfo;

    UInt32 errorFlags = er.GetErrorFlags();

    if (errorFlags != 0 || !er.ErrorMessage.IsEmpty()) {
      {
        if (level != 0) {
          LOG_WARN() << "error arc.Path: " << arc.Path;
        }
      }

      if (errorFlags != 0) {
        {
          LOG_WARN() << "ERRORS:" << errorFlags;
        }
        NumOpenArcErrors++;
        ThereIsError_in_Current = true;
      }

      if (!er.ErrorMessage.IsEmpty()) {
        {
          LOG_WARN() << "ERRORS:" << er.ErrorMessage;
        }
        NumOpenArcErrors++;
        ThereIsError_in_Current = true;
      }
    }

    UInt32 warningFlags = er.GetWarningFlags();

    if (warningFlags != 0 || !er.WarningMessage.IsEmpty()) {
      {
        if (level != 0) {
          LOG_WARN() << "warning arc.Path: " << arc.Path;
        }
      }

      if (warningFlags != 0) {
        {
          LOG_WARN() << "WARNINGS:" << warningFlags;
        }
        NumOpenArcWarnings++;
        ThereIsWarning_in_Current = true;
      }

      if (!er.WarningMessage.IsEmpty()) {
        {
          LOG_WARN() << "WARNINGS:" << er.WarningMessage;
        }
        NumOpenArcWarnings++;
        ThereIsWarning_in_Current = true;
      }
    }

    if (er.ErrorFormatIndex >= 0) {
      {
        Print_ErrorFormatIndex_Warning(codecs, arc);
      }
      ThereIsWarning_in_Current = true;
    }
  }

  if (result == S_OK) {
    {
      RINOK(Print_OpenArchive_Props(codecs, arcLink))
    }
  } else {
    NumCantOpenArcs++;
    {
      LOG_ERROR() << kError << current_archive_path_;
      const HRESULT res = Print_OpenArchive_Error(codecs, arcLink);
      RINOK(res)
      if (result == S_FALSE) {
      } else {
        if (result == E_OUTOFMEMORY) {
          LOG_WARN() << "Can't allocate required memory";
        } else {
          LOG_WARN() << NError::MyFormatMessage(result);
        }
      }
    }
  }

  return CheckBreak2();
}

HRESULT Zip7ExtractorImpl::ThereAreNoFiles() {
  LOG_INFO() << kNoFiles;
  return CheckBreak2();
}

HRESULT Zip7ExtractorImpl::ExtractResult(HRESULT result) {
  MT_LOCK

  if (result == S_OK) {
    if (num_file_errors_in_current_ == 0 && !ThereIsError_in_Current) {
      if (ThereIsWarning_in_Current)
        NumArcsWithWarnings++;
      else
        NumOkArcs++;
      {
        LOG_INFO() << kEverythingIsOk;
      }
    } else {
      NumArcsWithError++;
      {
        if (num_file_errors_in_current_ != 0) {
          LOG_WARN() << "Sub items Errors: " << num_file_errors_in_current_;
        }
      }
    }
  } else {
    // we don't update NumArcsWithError, if error is not related to archive data.
    if (result == E_ABORT || result == HRESULT_FROM_WIN32(ERROR_DISK_FULL)) return result;
    NumArcsWithError++;

    {
      // *_se << endl << kError;
      if (result == E_OUTOFMEMORY) {
        //*_se << kMemoryExceptionMessage;
      } else {
        //*_se << NError::MyFormatMessage(result);
      }
    }
  }

  return CheckBreak2();
}

HRESULT Zip7ExtractorImpl::Open_CheckBreak() {
  LOG_TRACE() << "[archive][" << NumTryArcs << "]" << current_archive_path_;
  return CheckBreak2();
}

HRESULT Zip7ExtractorImpl::Open_SetTotal(const UInt64 *files, const UInt64 *bytes) {
  if (!MultiArcMode) {
    if (files) {
      total_files_defined_ = true;
    } else {
      total_files_defined_ = false;
    }

    if (bytes) {
      total_bytes_ = *bytes;
    }
  }
  LOG_TRACE() << "[archive][" << NumTryArcs << "]" << current_archive_path_ << " percent total: " << total_bytes_;
  return CheckBreak2();
}

HRESULT Zip7ExtractorImpl::Open_SetCompleted(const UInt64 *files, const UInt64 *bytes) {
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
    //
    LOG_TRACE() << "[archive][" << NumTryArcs << "]" << current_archive_path_ << " files: " << file_count_
                << ", bytes: " << completed_bytes_;
  }

  return CheckBreak2();
}

HRESULT Zip7ExtractorImpl::Open_Finished() {
  LOG_INFO() << "[archive][" << NumTryArcs << "]" << current_archive_path_ << " files: " << file_count_
             << ", completed bytes: " << completed_bytes_ << ", total bytes: " << total_bytes_;
  if (progress_callback_) {
    progress_callback_->OnStartWithTotal(StringUtil::Utf16ToUtf8((const wchar_t *)current_archive_path_), total_bytes_);
  }
  return S_OK;
}

#ifndef Z7_NO_CRYPTO

HRESULT Zip7ExtractorImpl::Open_CryptoGetTextPassword(BSTR *password) {
  *password = nullptr;
  RINOK(CheckBreak2())

  if (!password_is_defined_) {
    password_is_defined_ = true;
  }
  LOG_TRACE() << "[archive][" << NumTryArcs << "]" << current_archive_path_ << " password " << password_;
  return StringToBstr(password_, password);
}
#endif

Zip7ExtractorImpl::Zip7ExtractorImpl() : need_write_archive_path_(true) { LOG_TRACE() << ""; }
Zip7ExtractorImpl::~Zip7ExtractorImpl() { LOG_TRACE() << ""; }

void Zip7ExtractorImpl::Init() {
  NumTryArcs = 0;

  ThereIsError_in_Current = false;
  ThereIsWarning_in_Current = false;

  NumOkArcs = 0;
  NumCantOpenArcs = 0;
  NumArcsWithError = 0;
  NumArcsWithWarnings = 0;

  NumOpenArcErrors = 0;
  NumOpenArcWarnings = 0;

  num_file_errors_ = 0;
  num_file_errors_in_current_ = 0;
}

bool Zip7ExtractorImpl::ExtractArchive(const std::string &archive_path, const std::string &archive_dir) {
  LOG_INFO() << "extract " << archive_path << " to " << archive_dir;

  err_msg_ = "";
  err_code_ = kNoZip7ErrorCode;
  need_exit_because_of_err_ = false;
  num_file_errors_ = 0;
  num_file_errors_in_current_ = 0;

  UStringVector command_strings;
  // parse command line
  {
    std::vector<std::string> extract_utf8_arg_lists;
    extract_utf8_arg_lists.push_back("7z.exe");
    extract_utf8_arg_lists.push_back("x");
    extract_utf8_arg_lists.push_back(archive_path);
    std::string archive_dir_arg = "-o" + archive_dir;
    extract_utf8_arg_lists.push_back(archive_dir_arg);
    extract_utf8_arg_lists.push_back("-aoa");
    extract_utf8_arg_lists.push_back("-bsp1");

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
    err_msg_ = "Not set archive path or archive output dir.";
    err_code_ = kNotSetArchiveParamErrorCode;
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
      err_code_ = kLoadCodecsFailedErrorCode;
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

  if (codecs->Formats.Size() == 0 && (is_extract_group_command || options.Command.CommandType == NCommandType::kList ||
                                      options.Command.IsFromUpdateGroup())) {
#ifdef Z7_EXTERNAL_CODECS
    if (!codecs->MainDll_ErrorPath.IsEmpty()) {
      UString s("Can't load module: ");
      s += fs2us(codecs->MainDll_ErrorPath);

      AString utf8_str;
      ConvertUnicodeToUTF8(s, utf8_str);
      err_msg_ = utf8_str;
      err_code_ = kCantLoadDllErrorCode;
      LOG_ERROR() << err_msg_;
      return false;
    }
#endif
    err_msg_ = "No codec format";
    err_code_ = kCodecsFormatErrorCode;
    LOG_ERROR() << err_msg_;
    return false;
  }

  CObjectVector<COpenType> types;
  if (!ParseOpenTypes(*codecs, options.ArcType, types)) {
    err_msg_ = "Unsupported archive type";
    err_code_ = kUnsupportedArchiveTypeErrorCode;
    LOG_ERROR() << err_msg_;
    return false;
  }

  CIntVector excludedFormats;
  FOR_VECTOR(k, options.ExcludedArcTypes) {
    CIntVector tempIndices;
    if (!codecs->FindFormatForArchiveType(options.ExcludedArcTypes[k], tempIndices) || tempIndices.Size() != 1) {
      err_msg_ = "Unsupported archive type";
      err_code_ = kUnsupportedArchiveTypeErrorCode;
      LOG_ERROR() << err_msg_;
      return false;
    }

    excludedFormats.AddToUniqueSorted(tempIndices[0]);
    // excludedFormats.Sort();
  }

#ifdef Z7_EXTERNAL_CODECS
  if (is_extract_group_command || options.Command.IsFromUpdateGroup() ||
      options.Command.CommandType == NCommandType::kHash || options.Command.CommandType == NCommandType::kBenchmark) {
    HRESULT res = _externalCodecs.Load();
    if (res != S_OK) {
      err_msg_ = "Load external codecs failed.";
      err_code_ = kLoadExternalCodecsFailedErrorCode;
      LOG_ERROR() << err_msg_;
      return false;
    }
  }
#endif

  int retCode = NExitCode::kSuccess;
  HRESULT hresultMain = S_OK;

  if (is_extract_group_command || options.Command.CommandType == NCommandType::kList) {
    UStringVector ArchivePathsSorted;
    UStringVector ArchivePathsFullSorted;
    {
      CDirItemsStat st;
      hresultMain = EnumerateDirItemsAndSort(options.arcCensor, NWildcard::k_RelatPath,
                                             UString(),  // addPathPrefix
                                             ArchivePathsSorted, ArchivePathsFullSorted, st, nullptr);
    }

    if (hresultMain == S_OK) {
      if (is_extract_group_command) {
#ifndef Z7_NO_CRYPTO
        this->password_is_defined_ = options.PasswordEnabled;
        this->password_ = options.Password;
#endif
        this->Init();
        this->MultiArcMode = (ArchivePathsSorted.Size() > 1);

        CExtractOptions eo;
        (CExtractOptionsBase &)eo = options.ExtractOptions;
        eo.StdInMode = options.StdInMode;
        eo.StdOutMode = options.StdOutMode;
        eo.YesToAll = options.YesToAll;
        eo.TestMode = options.Command.IsTestCommand();

#ifndef Z7_SFX
        eo.Properties = options.Properties;
#endif

        UString errorMessage;
        detail::CDecompressStat stat;
        CHashBundle hb;
        IHashCalc *hashCalc = NULL;

        if (!options.HashMethods.IsEmpty()) {
          hashCalc = &hb;
          HRESULT res = hb.SetMethods(EXTERNAL_CODECS_VARS_L options.HashMethods);
          if (res != S_OK) {
            err_code_ = kHashMethodErrorCode;
            err_msg_ = "HashMethods SetMethods failed";
            LOG_ERROR() << err_msg_;
            return false;
          }
        }

        hresultMain = Extract(codecs, types, excludedFormats, ArchivePathsSorted, ArchivePathsFullSorted,
                              options.Censor.Pairs.Front().Head, eo, this, this, this, hashCalc, errorMessage, stat);

        if (!errorMessage.IsEmpty()) {
          LOG_WARN() << "ERROR:" << errorMessage;
          if (hresultMain == S_OK) {
            hresultMain = E_FAIL;
          }
        }

        bool isError = false;
        {
          if (NumTryArcs > 1) {
            LOG_INFO() << "Archives: " << NumTryArcs;
            LOG_INFO() << "OK archives: " << NumOkArcs;
          }
        }
        if (NumCantOpenArcs != 0) {
          isError = true;
          LOG_WARN() << "Can't open as archive: " << NumCantOpenArcs;
        }
        if (NumArcsWithError != 0) {
          isError = true;
          LOG_WARN() << "Archives with Errors: " << NumArcsWithError;
        }
        {
          if (NumArcsWithWarnings != 0) {
            LOG_WARN() << "Archives with Warnings: " << NumArcsWithWarnings;
          }

          if (NumOpenArcWarnings != 0) {
            LOG_WARN() << "Warnings: " << NumOpenArcWarnings;
          }
        }
        if (NumOpenArcErrors != 0) {
          isError = true;
          LOG_WARN() << "Open Errors: " << NumOpenArcErrors;
        }
        if (isError) {
          retCode = NExitCode::kFatalError;
        }
        {
          if (NumArcsWithError != 0 || num_file_errors_ != 0) {
            {
              if (num_file_errors_ != 0) {
                LOG_WARN() << "Sub items Errors: " << num_file_errors_;
              }
            }
          } else if (hresultMain == S_OK) {
            if (stat.NumFolders != 0) {
              LOG_INFO() << "Folders: " << stat.NumFolders;
            }
            if (stat.NumFiles != 1 || stat.NumFolders != 0 || stat.NumAltStreams != 0) {
              LOG_INFO() << "Files: " << stat.NumFiles;
            }
            if (stat.NumAltStreams != 0) {
              LOG_INFO() << "Alternate Streams: " << stat.NumAltStreams;
              LOG_INFO() << "Alternate Streams Size: " << stat.AltStreams_UnpackSize;
            }

            LOG_INFO() << "Size:       " << stat.UnpackSize << ", " << "Compressed: " << stat.PackSize;
            if (hashCalc) {
            }
          }
        }
      }
    }
  }
  if (retCode != NExitCode::kSuccess) {
    return false;
  }

  if (progress_callback_) {
    progress_callback_->OnDone(StringUtil::Utf16ToUtf8((const wchar_t *)current_archive_path_));
  }

  return true;
}

EZip7ErrorCode Zip7ExtractorImpl::GetErrorInfo(std::string &err_msg) const {
  err_msg = err_msg_;
  return err_code_;
}

END_NAMESPACE_ZIP7_WRAPPER
