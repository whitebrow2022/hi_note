#pragma once

#include "x_plat_lib_name_base/x_plat_lib_name_base_export.h"

// stl headers
#include <string>
#include <unordered_map>

#define BEGIN_NAMESPACE_X_MMKV BEGIN_NAMESPACE_X_PLAT_LIB_NAME_BASE namespace x_mmkv {
#define END_NAMESPACE_X_MMKV \
  }                          \
  END_NAMESPACE_X_PLAT_LIB_NAME_BASE
#define X_MMKV X_PLAT_LIB_NAME_BASE::x_mmkv

BEGIN_NAMESPACE_X_MMKV

std::string X_PLAT_LIB_NAME_BASE_API GetXMmkvValue(const std::string& kv_file_name, const std::string& kv_data_folder,
                                                   const std::string& key);

bool X_PLAT_LIB_NAME_BASE_API SetXMmkvValue(const std::string& kv_file_name, const std::string& kv_data_folder,
                                            const std::string& key, const std::string& value);

std::unordered_map<std::string, std::string> X_PLAT_LIB_NAME_BASE_API
GetAllXMmkvData(const std::string& kv_file_name, const std::string& kv_data_folder);

END_NAMESPACE_X_MMKV
