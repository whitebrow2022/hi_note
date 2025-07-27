#include "zip7_lister_impl.h"

#include <string>
#include <vector>

#include "7z_detail/c/7z_types.h"
//
#include "7z_detail/cpp/7zip/ui/common/archive_command_line.h"
#include "7z_detail/cpp/7zip/ui/common/exit_code.h"
#include "7z_detail/cpp/common/my_string.h"
#include "7z_detail/cpp/common/utf_convert.h"
//
#include "detail/list.h"
#include "log/logger.h"

BEGIN_NAMESPACE_ZIP7_WRAPPER

Zip7ListerImpl::Zip7ListerImpl()
    : total_bytes_(0),
      MultiArcMode(false)
#ifndef Z7_NO_CRYPTO
      ,
      PasswordIsDefined(false)
#endif

{
}

Zip7ListerImpl::~Zip7ListerImpl() {}

bool Zip7ListerImpl::ListArchive(const std::string &archive_path) {
  archive_path_ = archive_path;
  LOG_INFO() << "list " << archive_path;

  err_msg_ = "";

  UStringVector command_strings;
  // parse command line
  {
    std::vector<std::string> extract_utf8_arg_lists;
    extract_utf8_arg_lists.push_back("7z.exe");
    extract_utf8_arg_lists.push_back("l");
    extract_utf8_arg_lists.push_back(archive_path);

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

  if (codecs->Formats.Size() == 0 && (is_extract_group_command || options.Command.CommandType == NCommandType::kList ||
                                      options.Command.IsFromUpdateGroup())) {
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
  if (is_extract_group_command || options.Command.IsFromUpdateGroup() ||
      options.Command.CommandType == NCommandType::kHash || options.Command.CommandType == NCommandType::kBenchmark) {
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
      if (!is_extract_group_command) {
        UInt64 numErrors = 0;
        UInt64 numWarnings = 0;
        ListOptions lo;
        lo.ExcludeDirItems = options.Censor.ExcludeDirItems;
        lo.ExcludeFileItems = options.Censor.ExcludeFileItems;
        lo.DisablePercents = options.DisablePercents;

        Password = options.Password;
        PasswordIsDefined = options.PasswordEnabled;

        hresultMain = ListArchives(lo, codecs, types, excludedFormats, options.StdInMode, ArchivePathsSorted,
                                   ArchivePathsFullSorted, options.ExtractOptions.NtOptions.AltStreams.Val,
                                   options.AltStreams.Val,  // we don't want to show AltStreams by default
                                   options.Censor.Pairs.Front().Head, options.EnableHeaders, options.TechMode,
                                   &options.Properties, numErrors, numWarnings, this);

        if (options.EnableHeaders) {
          if (numWarnings > 0) {
            LOG_WARN() << "Warnings: " << numWarnings;
          }
        }

        if (numErrors > 0) {
          if (options.EnableHeaders) {
            LOG_WARN() << "Errors: " << numErrors;
          }
          retCode = NExitCode::kFatalError;
        }
      }
    }
  }

  bool ret = false;
  if (hresultMain == S_OK) {
    LOG_INFO() << "success";
    ret = true;
  } else {
    LOG_ERROR() << "failed: " << hresultMain;
  }

  return ret;
}

HRESULT Zip7ListerImpl::Open_CheckBreak() { return CheckBreak2(); }

HRESULT Zip7ListerImpl::Open_SetTotal(const UInt64 * /*files*/, const UInt64 *bytes) {
  if (!MultiArcMode) {
    if (bytes) {
      total_bytes_ = *bytes;
    }
  }

  return CheckBreak2();
}

HRESULT Zip7ListerImpl::Open_SetCompleted(const UInt64 * /*files*/, const UInt64 * /*bytes*/) { return CheckBreak2(); }

HRESULT Zip7ListerImpl::Open_Finished() {
  LOG_INFO() << archive_path_ << " total bytes: " << total_bytes_;
  archive_size_ = total_bytes_;
  return S_OK;
}

#ifndef Z7_NO_CRYPTO

HRESULT Zip7ListerImpl::Open_CryptoGetTextPassword(BSTR *password) {
  *password = NULL;
  RINOK(CheckBreak2())

  if (!PasswordIsDefined) {
    PasswordIsDefined = true;
  }
  return StringToBstr(Password, password);
}

void Zip7ListerImpl::Init() {}

HRESULT Zip7ListerImpl::CheckBreak2() const {
  if (list_callback_) {
    if (list_callback_->OnCheckBreak()) {
      return E_ABORT;
    }
  }
  return S_OK;
}

#endif

END_NAMESPACE_ZIP7_WRAPPER
