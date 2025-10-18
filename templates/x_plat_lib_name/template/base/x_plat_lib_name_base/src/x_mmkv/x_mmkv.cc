#include "x_plat_lib_name_base/x_mmkv/x_mmkv.h"

#include <mutex>

#include "x_mmkv_impl.h"
#include "x_plat_lib_name_base/log/logger.h"

BEGIN_NAMESPACE_X_MMKV

std::string X_PLAT_LIB_NAME_BASE_API GetXMmkvValue(const std::string& kv_file_name, const std::string& kv_data_folder,
                                                   const std::string& key) {
  std::string ret_value;
  XMMKV_Initialize(kv_data_folder.c_str(), XMMKV_LL_Error, nullptr);
  XMMKV kv_handle = XMMKV_GetInstance(kv_file_name.c_str(), "", kv_data_folder.c_str(), true);
  do {
    size_t limit = 0;
    auto err = XMMKV_GetBytesLength(kv_handle, key.c_str(), &limit);
    if (XMMKV_EC_OK != err) {
      break;
    }

    std::string result(limit, '\0');
    size_t len = 0;
    err = XMMKV_GetBytes(kv_handle, key.c_str(), reinterpret_cast<uint8_t*>(result.data()), limit, &len);
    if (XMMKV_EC_OK != err) {
      break;
    }

    result.resize(len);

    ret_value = result;
  } while (false);

  XMMKV_Close(kv_handle);
  return ret_value;
}

bool X_PLAT_LIB_NAME_BASE_API SetXMmkvValue(const std::string& kv_file_name, const std::string& kv_data_folder,
                                            const std::string& key, const std::string& value) {
  bool ret = false;
  XMMKV_Initialize(kv_data_folder.c_str(), XMMKV_LL_Error, nullptr);
  XMMKV kv_handle = XMMKV_GetInstance(kv_file_name.c_str(), "", kv_data_folder.c_str(), true);
  {
    auto err = XMMKV_SetBytes(kv_handle,                                                    //
                              key.c_str(),                                                  //
                              reinterpret_cast<uint8_t*>(const_cast<char*>(value.data())),  //
                              value.size());

    LOG_INFO() << " xmmkv errcode is " << err;

    ret = (XMMKV_EC_OK == err);
  }

  XMMKV_Close(kv_handle);
  return ret;
}

std::unordered_map<std::string, std::string> X_PLAT_LIB_NAME_BASE_API
GetAllXMmkvData(const std::string& kv_file_name, const std::string& kv_data_folder) {
  std::unordered_map<std::string, std::string> all_game_list;
  XMMKV_Initialize(kv_data_folder.c_str(), XMMKV_LL_Error, nullptr);
  XMMKV kv_handle = XMMKV_GetInstance(kv_file_name.c_str(), "", kv_data_folder.c_str(), true);
  {
    size_t all_keys_size = 0;
    const char** all_keys = XMMKV_AllKeys(kv_handle, &all_keys_size);

    for (size_t index = 0; index < all_keys_size; ++index) {
      std::string key = all_keys[index];
      LOG_INFO() << "key: " << key;

      size_t limit = 0;
      auto err = XMMKV_GetBytesLength(kv_handle, key.c_str(), &limit);
      if (XMMKV_EC_OK != err) {
        continue;
      }

      std::string result(limit, '\0');
      size_t len = 0;
      err = XMMKV_GetBytes(kv_handle, key.c_str(), reinterpret_cast<uint8_t*>(result.data()), limit, &len);
      if (XMMKV_EC_OK != err) {
        continue;
      }

      result.resize(len);
      all_game_list[key] = result;
    }
  }

  XMMKV_Close(kv_handle);
  return all_game_list;
}

END_NAMESPACE_X_MMKV
