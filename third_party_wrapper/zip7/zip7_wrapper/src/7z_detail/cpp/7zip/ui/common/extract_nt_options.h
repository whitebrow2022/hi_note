#pragma once

#include "7z_detail/cpp/common/my_types.h"

struct CExtractNtOptions {
  CBoolPair NtSecurity;
  CBoolPair SymLinks;
  CBoolPair SymLinks_AllowDangerous;
  CBoolPair HardLinks;
  CBoolPair AltStreams;
  bool ReplaceColonForAltStream;
  bool WriteToAltStreamIfColon;

  bool ExtractOwner;

  bool PreAllocateOutFile;

  // used for hash arcs only, when we open external files
  bool PreserveATime;
  bool OpenShareForWrite;

  UInt64 MemLimit;

  CExtractNtOptions()
      : ReplaceColonForAltStream(false),
        WriteToAltStreamIfColon(false),
        ExtractOwner(false),
        PreserveATime(false),
        OpenShareForWrite(false),
        MemLimit((UInt64)(Int64)-1) {
    SymLinks.Val = true;
    SymLinks_AllowDangerous.Val = false;
    HardLinks.Val = true;
    AltStreams.Val = true;

    PreAllocateOutFile =
#ifdef _WIN32
        true;
#else
        false;
#endif
  }
};
