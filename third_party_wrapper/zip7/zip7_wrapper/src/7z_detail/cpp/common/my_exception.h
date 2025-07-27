#pragma once

#include "7z_detail/cpp/common/my_windows.h"

struct CSystemException {
  HRESULT ErrorCode;
  CSystemException(HRESULT errorCode) : ErrorCode(errorCode) {}
};
