#pragma once

//
#include "7z_detail/cpp/7zip/ui/common/dir_item.h"
#include "7z_detail/cpp/7zip/ui/common/update_action.h"

//
#include "7z_detail/cpp/7zip/archive/IArchive.h"

struct CUpdatePair {
  NUpdateArchive::NPairState::EEnum State;
  int ArcIndex;
  int DirIndex;
  int HostIndex;  // >= 0 for alt streams only, contains index of host pair

  CUpdatePair() : ArcIndex(-1), DirIndex(-1), HostIndex(-1) {}
};

void GetUpdatePairInfoList(const CDirItems &dirItems, const CObjectVector<CArcItem> &arcItems,
                           NFileTimeType::EEnum fileTimeType, CRecordVector<CUpdatePair> &updatePairs);
