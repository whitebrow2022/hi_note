#pragma once

//
#include "7z_detail/cpp/common/wildcard.h"

//
#include "7z_detail/cpp/7zip/ui/common/dir_item.h"

HRESULT EnumerateItems(const NWildcard::CCensor &censor, NWildcard::ECensorPathMode pathMode,
                       const UString &addPathPrefix, CDirItems &dirItems);

struct CMessagePathException : public UString {
  CMessagePathException(const char *a, const wchar_t *u = NULL);
  CMessagePathException(const wchar_t *a, const wchar_t *u = NULL);
};

HRESULT EnumerateDirItemsAndSort(NWildcard::CCensor &censor, NWildcard::ECensorPathMode pathMode,
                                 const UString &addPathPrefix, UStringVector &sortedPaths,
                                 UStringVector &sortedFullPaths, CDirItemsStat &st, IDirItemsCallback *callback);

#ifdef _WIN32
void ConvertToLongNames(NWildcard::CCensor &censor);
#endif
