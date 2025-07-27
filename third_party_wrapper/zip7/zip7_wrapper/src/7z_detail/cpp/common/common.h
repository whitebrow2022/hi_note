#pragma once

#if defined(_MSC_VER) && _MSC_VER >= 1800
#pragma warning(disable : 4464)  // relative include path contains '..'
#endif

#include "7z_detail/c/precomp.h"
#include "7z_detail/cpp/common/common0.h"
#include "7z_detail/cpp/common/my_windows.h"

/*
This file is included to all cpp files in 7-Zip.
Each folder contains StdAfx.h file that includes "common.h".
So 7-Zip includes "common.h" in both modes:
  with precompiled StdAfx.h
and
  without precompiled StdAfx.h

include "common.h" before other h files of 7-zip,
   if you need predefined macros.
do not include "common.h", if you need only interfaces,
   and you don't need predefined macros.
*/
