#include "mmkv_wrapper/mmkv_wrapper.h"

// stl
#include <atomic>
#include <cstdint>
#include <mutex>

#define FORCE_POSIX
#pragma warning(push)
#pragma warning(disable : 4201)
#include "MMKV.h"
#pragma warning(pop)

//
#include "spdlog_wrapper/log/logger.h"

namespace {
void MmkvLogHandler(MMKVLogLevel level, const char* file, int line, const char* function, MMKVLog_t message) {
  if (level == MMKVLogNone) {
    return;
  }
  SPDLOG_WRAPPER::SpdLogLogger::LogLevel spd_log_level = SPDLOG_WRAPPER::SpdLogLogger::kTraceLogLevel;
  switch (level) {
    case MMKVLogDebug:
      spd_log_level = SPDLOG_WRAPPER::SpdLogLogger::kDebugLogLevel;
      break;
    case MMKVLogInfo:
      spd_log_level = SPDLOG_WRAPPER::SpdLogLogger::kInfoLogLevel;
      break;
    case MMKVLogError:
      spd_log_level = SPDLOG_WRAPPER::SpdLogLogger::kErrorLogLevel;
      break;
    case MMKVLogWarning:
      spd_log_level = SPDLOG_WRAPPER::SpdLogLogger::kWarnLogLevel;
      break;
    default:
      break;
  }

  SPDLOG_WRAPPER::SpdLogLogger::GetInstance()->Log(spd_log_level, file, line, function, message);
}
}  // namespace

namespace {
enum MmkvErrorCode {
  kOkMmkv = 0,
  kFailedMmkv,
  kInvalidInstanceMmkv,
  kKeyNotFoundMmkv,
  kInvalidValueBufferMmkv,
};
}

namespace {
std::mutex g_mmkv_table_mutex;
std::unordered_map<MMKV*, uint32_t> g_mmkv_table;
constexpr char kDefaultMmkvStoreName[] = "x_mmkv.default";

MMKV* OpenMmkvWithId(const char* kv_id, const char* crypt_key, const char* root_path, MMKVMode mode) {
  std::string kv_id_str(kv_id ? kv_id : "");
  std::string crypt_key_str(crypt_key ? crypt_key : "");
  MMKVPath_t kv_path_str = string2MMKVPath_t(root_path ? root_path : "");

  MMKV* kv_inst =
      MMKV::mmkvWithID(kv_id_str.empty() ? kDefaultMmkvStoreName : kv_id_str, mode,
                       crypt_key_str.empty() ? nullptr : &crypt_key_str, kv_path_str.empty() ? nullptr : &kv_path_str);
  if (!kv_inst) {
    return nullptr;
  }

  {
    std::lock_guard<std::mutex> lock(g_mmkv_table_mutex);
    if (g_mmkv_table.find(kv_inst) == g_mmkv_table.end()) {
      g_mmkv_table[kv_inst] = 1;
    } else {
      g_mmkv_table[kv_inst]++;
    }
  }
  return kv_inst;
}
void CloseMmkv(MMKV* kv_inst) {
  std::lock_guard<std::mutex> lock(g_mmkv_table_mutex);
  if (g_mmkv_table.find(kv_inst) != g_mmkv_table.end()) {
    if (0 == --g_mmkv_table[kv_inst]) {
      g_mmkv_table.erase(kv_inst);
      kv_inst->close();
    }
  }
}

MmkvErrorCode SetBytes(MMKV* kv_inst, const char* key, const uint8_t* buf, size_t length) {
  if (!kv_inst) {
    return kInvalidInstanceMmkv;
  }
  {
    std::lock_guard<std::mutex> lock(g_mmkv_table_mutex);
    if (g_mmkv_table.count(kv_inst) == 0) {
      return kInvalidInstanceMmkv;
    }
    if (g_mmkv_table[kv_inst] == 0) {
      g_mmkv_table.erase(kv_inst);
      return kInvalidInstanceMmkv;
    }
  }
  if (!key) {
    return kKeyNotFoundMmkv;
  }

  mmkv::MMBuffer data(reinterpret_cast<void*>(const_cast<uint8_t*>(buf)), length);
  return kv_inst->set(data, key) ? kOkMmkv : kFailedMmkv;
}
MmkvErrorCode GetBytesLength(MMKV* kv_inst, const char* key, size_t* length) {
  if (!kv_inst) {
    return kInvalidInstanceMmkv;
  }
  {
    std::lock_guard<std::mutex> lock(g_mmkv_table_mutex);
    if (g_mmkv_table.count(kv_inst) == 0) {
      return kInvalidInstanceMmkv;
    }
    if (g_mmkv_table[kv_inst] == 0) {
      g_mmkv_table.erase(kv_inst);
      return kInvalidInstanceMmkv;
    }
  }
  if (!key) {
    return kKeyNotFoundMmkv;
  }

  if (!kv_inst->containsKey(key)) {
    return kKeyNotFoundMmkv;
  }

  if (!length) {
    return kInvalidValueBufferMmkv;
  }

  auto data = kv_inst->getBytes(key);
  *length = data.length();
  return kOkMmkv;
}
MmkvErrorCode GetBytes(MMKV* kv_inst, const char* key, uint8_t* buf, size_t limit, size_t* length) {
  if (!kv_inst) {
    return kInvalidInstanceMmkv;
  }
  {
    std::lock_guard<std::mutex> lock(g_mmkv_table_mutex);
    if (g_mmkv_table.count(kv_inst) == 0) {
      return kInvalidInstanceMmkv;
    }
    if (g_mmkv_table[kv_inst] == 0) {
      g_mmkv_table.erase(kv_inst);
      return kInvalidInstanceMmkv;
    }
  }
  if (!key) {
    return kKeyNotFoundMmkv;
  }

  if (!kv_inst->containsKey(key)) {
    return kKeyNotFoundMmkv;
  }

  size_t copy_len = 0;
  auto data = kv_inst->getBytes(key);

  copy_len = limit < data.length() ? limit : data.length();
  memcpy(buf, data.getPtr(), copy_len);

  if (length) {
    *length = copy_len;
  }

  return kOkMmkv;
}
}  // namespace

BEGIN_NAMESPACE_MMKV_WRAPPER

MMKV_WRAPPER_API const char* GetVersion() { return "1.0.0.0"; }

class KvStore::Impl {
 public:
  MMKV* kv_inst{nullptr};
};

KvStore::KvStore() : impl_(new Impl()) {}
KvStore::~KvStore() {}

bool KvStore::Init(const std::string& root_dir) {
  MMKVPath_t root_dir_kv_path = string2MMKVPath_t(root_dir);
  if (root_dir_kv_path.empty()) {
    return false;
  }
  MMKV::initializeMMKV(root_dir_kv_path, MMKVLogInfo, MmkvLogHandler);
  return true;
}
void KvStore::Uninit() {
  g_mmkv_table.clear();
  MMKV::onExit();
}

std::string KvStore::GetRoot() { return MMKVPath_t2String(MMKV::getRootDir()); }
KvStore KvStore::GetStore(const std::string& story_id, const std::string& crypt_key, const std::string& root,
                          bool multiple_process) {
  KvStore kv_store;
  MMKV* kv_inst = OpenMmkvWithId(story_id.c_str(), crypt_key.c_str(), root.c_str(),
                                 multiple_process ? MMKV_MULTI_PROCESS : MMKV_SINGLE_PROCESS);
  kv_store.impl_->kv_inst = kv_inst;
  return kv_store;
}

std::vector<std::string> KvStore::AllKeys() {
  std::vector<std::string> key_list;
  if (!impl_->kv_inst) {
    return key_list;
  }
  {
    std::lock_guard<std::mutex> lock(g_mmkv_table_mutex);
    if (g_mmkv_table.count(impl_->kv_inst) == 0) {
      return key_list;
    }
    if (g_mmkv_table[impl_->kv_inst] == 0) {
      g_mmkv_table.erase(impl_->kv_inst);
      return key_list;
    }
  }
  key_list = impl_->kv_inst->allKeys();
  return key_list;
}
bool KvStore::Contains(const std::string& key) const {
  if (!impl_->kv_inst) {
    return false;
  }
  {
    std::lock_guard<std::mutex> lock(g_mmkv_table_mutex);
    if (g_mmkv_table.count(impl_->kv_inst) == 0) {
      return false;
    }
    if (g_mmkv_table[impl_->kv_inst] == 0) {
      g_mmkv_table.erase(impl_->kv_inst);
      return false;
    }
  }
  if (key.empty()) {
    return false;
  }
  return impl_->kv_inst->containsKey(key);
}

bool KvStore::SetStringValue(const std::string& key, const std::string& value) {
  if (!impl_->kv_inst) {
    return false;
  }
  if (SetBytes(impl_->kv_inst, key.c_str(), reinterpret_cast<const uint8_t*>(value.c_str()), value.length()) !=
      kOkMmkv) {
    return false;
  }
  return true;
}
std::string KvStore::GetStringValue(const std::string& key) {
  if (!impl_->kv_inst) {
    return "";
  }
  size_t value_len = 0;
  if (GetBytesLength(impl_->kv_inst, key.c_str(), &value_len) != kOkMmkv) {
    return "";
  }
  if (value_len == 0) {
    return "";
  }
  std::string value(value_len, '\0');
  size_t len = 0;
  if (GetBytes(impl_->kv_inst, key.c_str(), reinterpret_cast<uint8_t*>(value.data()), value_len, &len) != kOkMmkv) {
    return "";
  }
  value.resize(len);
  return value;
}

END_NAMESPACE_MMKV_WRAPPER
