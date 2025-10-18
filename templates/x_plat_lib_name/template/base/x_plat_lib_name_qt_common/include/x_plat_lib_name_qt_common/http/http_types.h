#pragma once

#include "x_plat_lib_name_qt_common/x_plat_lib_name_qt_common_export.h"

BEGIN_NAMESPACE_X_PLAT_LIB_NAME_QT_COMMON

enum HttpStatus {
  eOK = 200,
  eMethodNotAllowed = 405,
};

enum HttpMethod {
  eUnknown = 0,
  eOptions = 1,
  eGet = 2,
  ePost = 3,
  eHead = 4,

  eUnsupported = 0x100
};

END_NAMESPACE_X_PLAT_LIB_NAME_QT_COMMON
