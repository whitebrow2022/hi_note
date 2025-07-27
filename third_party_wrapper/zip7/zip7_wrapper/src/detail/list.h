#pragma once

#include "zip7_wrapper/zip7_wrapper_export.h"

//
#include "7z_detail/cpp/common/wildcard.h"

//
#include "7z_detail/cpp/7zip/ui/common/load_codecs.h"

//
#include "7z_detail/cpp/7zip/ui/common/property.h"

//
#include "7z_detail/cpp/7zip/ui/common/open_archive.h"

BEGIN_NAMESPACE_ZIP7_WRAPPER

struct ListOptions {
  bool ExcludeDirItems;
  bool ExcludeFileItems;
  bool DisablePercents;

  ListOptions() : ExcludeDirItems(false), ExcludeFileItems(false), DisablePercents(false) {}
};

HRESULT ListArchives(const ListOptions &listOptions, CCodecs *codecs, const CObjectVector<COpenType> &types,
                     const CIntVector &excludedFormats, bool stdInMode, UStringVector &archivePaths,
                     UStringVector &archivePathsFull, bool processAltStreams, bool showAltStreams,
                     const NWildcard::CCensorNode &wildcardCensor, bool enableHeaders, bool techMode,
#ifndef Z7_SFX
                     const CObjectVector<CProperty> *props,
#endif
                     UInt64 &errors, UInt64 &numWarnings, IOpenCallbackUI *callback);

END_NAMESPACE_ZIP7_WRAPPER
