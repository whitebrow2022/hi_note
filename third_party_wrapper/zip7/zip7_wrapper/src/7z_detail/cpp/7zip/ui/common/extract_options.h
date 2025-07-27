#pragma once

//
#include "7z_detail/cpp/windows/file_find.h"

//
#include "7z_detail/cpp/7zip/archive/IArchive.h"

//
#include "7z_detail/cpp/7zip/ui/common/extract_mode.h"
#include "7z_detail/cpp/7zip/ui/common/extract_nt_options.h"
#include "7z_detail/cpp/7zip/ui/common/property.h"

struct CExtractOptionsBase {
  CBoolPair ElimDup;

  bool ExcludeDirItems;
  bool ExcludeFileItems;

  bool PathMode_Force;
  bool OverwriteMode_Force;
  NExtract::NPathMode::EEnum PathMode;
  NExtract::NOverwriteMode::EEnum OverwriteMode;
  NExtract::NZoneIdMode::EEnum ZoneMode;

  CExtractNtOptions NtOptions;

  FString OutputDir;
  UString HashDir;

  CExtractOptionsBase()
      : ExcludeDirItems(false),
        ExcludeFileItems(false),
        PathMode_Force(false),
        OverwriteMode_Force(false),
        PathMode(NExtract::NPathMode::kFullPaths),
        OverwriteMode(NExtract::NOverwriteMode::kAsk),
        ZoneMode(NExtract::NZoneIdMode::kNone) {}
};

struct CExtractOptions : public CExtractOptionsBase {
  bool StdInMode;
  bool StdOutMode;
  bool YesToAll;
  bool TestMode;

// bool ShowDialog;
// bool PasswordEnabled;
// UString Password;
#ifndef Z7_SFX
  CObjectVector<CProperty> Properties;
#endif

  /*
  #ifdef Z7_EXTERNAL_CODECS
  CCodecs *Codecs;
  #endif
  */

  CExtractOptions() : StdInMode(false), StdOutMode(false), YesToAll(false), TestMode(false) {}
};
