#pragma once

#include "mmkv_wrapper/mmkv_wrapper_export.h"

// stl
#include <string>
#include <vector>

BEGIN_NAMESPACE_MMKV_WRAPPER

MMKV_WRAPPER_API const char* GetVersion();

class MMKV_WRAPPER_API KvStore {
  class Impl;

 public:
  KvStore();
  ~KvStore();

 public:
  static bool Init(const std::string& root_dir);
  static void Uninit();

  static std::string GetRoot();
  static KvStore GetStore(const std::string& story_id, const std::string& crypt_key, const std::string& root,
                          bool multiple_process = true);

  std::vector<std::string> AllKeys();
  bool Contains(const std::string& key) const;

  bool SetStringValue(const std::string& key, const std::string& value);
  std::string GetStringValue(const std::string& key);

 private:
  Impl* impl_{nullptr};
};

END_NAMESPACE_MMKV_WRAPPER
