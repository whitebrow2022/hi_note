#pragma once

#include "7z_detail/c/7z_types.h"
#include "7z_detail/cpp/common/common0.h"

// typedef int HRes;
// typedef HRESULT HRes;

struct CBoolPair {
  bool Val;
  bool Def;

  CBoolPair() : Val(false), Def(false) {}

  void Init() {
    Val = false;
    Def = false;
  }

  void SetTrueTrue() {
    Val = true;
    Def = true;
  }

  void SetVal_as_Defined(bool val) {
    Val = val;
    Def = true;
  }
};
