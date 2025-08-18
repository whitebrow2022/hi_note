#include "hello_mmkv.h"

// stl
#include <iostream>

// spdlog
#include "spdlog_wrapper/log/logger.h"

//
#include "mmkv_wrapper/mmkv_wrapper.h"

void DoWork() {
  LOG_INFO() << "begin: ";
  std::string kv_data_dir = GetAppExeDir();
  MMKV_WRAPPER::KvStore::Init(kv_data_dir);
  {
    MMKV_WRAPPER::KvStore kv_store = MMKV_WRAPPER::KvStore::GetStore("mmkv.dat", "", kv_data_dir);
    {
      constexpr char kKey[] = "name";
      constexpr char kValue[] = "whitebrow";
      kv_store.SetStringValue(kKey, kValue);
      std::string value = kv_store.GetStringValue(kKey);

      LOG_INFO() << "kKey: " << kKey << ", kValue: " << kValue << ", value: " << value;
    }
    {
      LOG_INFO() << "AllKeys begin: ";
      auto all_keys = kv_store.AllKeys();
      for (auto key : all_keys) {
        std::string value = kv_store.GetStringValue(key);
        LOG_INFO() << "key: " << key << ", value: " << value;
      }
      LOG_INFO() << "AllKeys end.";
    }
  }
  MMKV_WRAPPER::KvStore::Uninit();
  LOG_INFO() << "end";
}

int main() {
  // init log
  std::string app_cache_dir = GetAppCacheDir();
  std::string log_full_path = app_cache_dir;
#if defined(WIN32)
  log_full_path += "\\";
#else
  log_full_path += "/";
#endif
  log_full_path += "hello_zlib.log";
  SPDLOG_WRAPPER::SpdLogLogger::GetInstance()->InitLog(log_full_path);

  DoWork();

  SPDLOG_WRAPPER::SpdLogLogger::GetInstance()->UnInitLog();
  return 0;
}
