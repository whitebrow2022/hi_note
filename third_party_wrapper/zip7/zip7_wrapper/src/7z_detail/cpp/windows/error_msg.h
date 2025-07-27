#pragma once

#include "7z_detail/cpp/common/my_string.h"

namespace NWindows {
namespace NError {

UString MyFormatMessage(DWORD errorCode);
inline UString MyFormatMessage(HRESULT errorCode) { return MyFormatMessage((DWORD)errorCode); }

}  // namespace NError
}  // namespace NWindows
