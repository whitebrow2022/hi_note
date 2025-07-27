#pragma once

#include "7z_detail/cpp/7zip/IDecl.h"
#include "7z_detail/cpp/common/my_types.h"

Z7_PURE_INTERFACES_BEGIN

#define Z7_IFACEM_IProgress(x) x(SetTotal(UInt64 total)) x(SetCompleted(const UInt64 *completeValue))

Z7_DECL_IFACE_7ZIP(IProgress, 0, 5){Z7_IFACE_COM7_PURE(IProgress)};

Z7_PURE_INTERFACES_END
