#pragma once

//
#include "7z_detail/cpp/windows/file_find.h"

//
#include "7z_detail/cpp/7zip/archive/IArchive.h"

//
#include "7z_detail/cpp/7zip/ui/common/archive_extract_callback.h"
#include "7z_detail/cpp/7zip/ui/common/extract_mode.h"
#include "7z_detail/cpp/7zip/ui/common/property.h"

//
#include "7z_detail/cpp/7zip/ui/common/load_codecs.h"

namespace detail {

struct CDecompressStat {
  UInt64 NumArchives;
  UInt64 UnpackSize;
  UInt64 AltStreams_UnpackSize;
  UInt64 PackSize;
  UInt64 NumFolders;
  UInt64 NumFiles;
  UInt64 NumAltStreams;

  void Clear() {
    NumArchives = UnpackSize = AltStreams_UnpackSize = PackSize = NumFolders = NumFiles = NumAltStreams = 0;
  }
};

HRESULT Extract(CCodecs *codecs, const CObjectVector<COpenType> &types, const CIntVector &excludedFormats,
                UStringVector &archivePaths, UStringVector &archivePathsFull,
                const NWildcard::CCensorNode &wildcardCensor, const CExtractOptions &options,
                IOpenCallbackUI *openCallback, IExtractCallbackUI *extractCallback,
                IFolderArchiveExtractCallback *faeCallback,
#ifndef Z7_SFX
                IHashCalc *hash,
#endif
                UString &errorMessage, CDecompressStat &st);

}  // namespace detail
