#pragma once

#include "x_plat_lib_name_base/x_plat_lib_name_base_export.h"

//
#include <stddef.h> /* size_t */

//
#include <memory>
#include <string>
#include <string_view>

BEGIN_NAMESPACE_X_PLAT_LIB_NAME_BASE

X_PLAT_LIB_NAME_BASE_API std::pair<std::unique_ptr<char[]>, size_t> ZlibDecompress(
    std::string_view compressed_bytes_view);

X_PLAT_LIB_NAME_BASE_API std::string ZlibCompress(std::string_view origin_bytes_view);

END_NAMESPACE_X_PLAT_LIB_NAME_BASE
