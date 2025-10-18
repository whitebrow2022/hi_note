#include "x_mmkv_impl.h"

#include <atomic>
#include <cstdint>
#include <mutex>

#define FORCE_POSIX
#pragma warning(push)
#pragma warning(disable : 4201)
#include "MMKV.h"
#pragma warning(pop)

#define XMMKV2MMKV(x) static_cast<MMKV *>(x)

#define DEFAULT_X_MMKV_STORE_NAME "x_mmkv.default"

std::mutex g_InstanceTableLock;
std::unordered_map<void *, uint32_t> g_InstanceTable;

std::vector<const char *> g_allKeysPtrArray;
std::vector<std::string> g_allKeysDataArray;

XMMKV OpenInstanceWithId(const char *kvId, const char *cryptKey, const char *rootPath, MMKVMode mode) {
  std::string kvIdString(kvId ? kvId : "");
  std::string crptKeyString(cryptKey ? cryptKey : "");
  MMKVPath_t pathKeyString = string2MMKVPath_t(rootPath ? rootPath : "");

  MMKV *instance = MMKV::mmkvWithID(kvIdString.empty() ? DEFAULT_X_MMKV_STORE_NAME : kvIdString, mode,
                                    crptKeyString.empty() ? nullptr : &crptKeyString,
                                    pathKeyString.empty() ? nullptr : &pathKeyString);

  if (!instance) return nullptr;

  std::lock_guard<std::mutex> l(g_InstanceTableLock);
  if (g_InstanceTable.find(instance) == g_InstanceTable.end()) {
    // instance not found, create one and set the reference count to 1
    g_InstanceTable[instance] = 1;
  } else {
    // instance found, increase the reference count
    g_InstanceTable[instance]++;
  }

  return instance;
}

void CloseInstance(XMMKV xmmkv) {
  std::lock_guard<std::mutex> l(g_InstanceTableLock);

  if (g_InstanceTable.find(xmmkv) != g_InstanceTable.end()) {
    // target found
    if (0 == --g_InstanceTable[xmmkv]) {
      // remove the target from table
      g_InstanceTable.erase(xmmkv);

      // close the MMKV instance
      XMMKV2MMKV(xmmkv)->close();
    }
  }
}

bool XMMKV_Initialize(const char *root, XMMKVLogLevel logLvl, XMMKV_LogHandler *logHandler) {
  MMKVPath_t rootStr = string2MMKVPath_t(root ? root : "");
  if (rootStr.empty()) {
    return false;
  }

  auto handler = reinterpret_cast<mmkv::LogHandler>(logHandler);
  MMKV::initializeMMKV(rootStr, (MMKVLogLevel)logLvl, handler);
  return true;
}

void XMMKV_Finalize() {
  g_InstanceTable.clear();
  MMKV::onExit();
}

const char *XMMKV_GetRoot() {
  //
  return MMKVPath_t2String(MMKV::getRootDir()).c_str();
}

XMMKV XMMKV_DefaultInstance(const char *cryptKey, bool multipleProcess) {
  return OpenInstanceWithId(DEFAULT_X_MMKV_STORE_NAME, cryptKey, nullptr,
                            multipleProcess ? MMKVMode::MMKV_MULTI_PROCESS : MMKVMode::MMKV_SINGLE_PROCESS);
}

XMMKV XMMKV_GetInstance(const char *kvId, const char *cryptKey, const char *rootPath, bool multipleProcess) {
  return OpenInstanceWithId(kvId, cryptKey, rootPath,
                            multipleProcess ? MMKVMode::MMKV_MULTI_PROCESS : MMKVMode::MMKV_SINGLE_PROCESS);
}

void XMMKV_Close(XMMKV xmmkv) { CloseInstance(xmmkv); }

const void XMMKV_Sync(XMMKV xmmkv, bool sync) {
  // find instance
  if (!g_InstanceTable.count(xmmkv)) return;

  // get reference count and validate instance
  if (0 == g_InstanceTable[xmmkv]) {
    g_InstanceTable.erase(xmmkv);
    return;
  }

  XMMKV2MMKV(xmmkv)->sync((SyncFlag)(sync));
}

bool XMMKV_Contains(XMMKV xmmkv, const char *key) {
  // find instance
  if (!g_InstanceTable.count(xmmkv)) return false;

  // get reference count and validate instance
  if (0 == g_InstanceTable[xmmkv]) {
    g_InstanceTable.erase(xmmkv);
    return false;
  }

  // validate key
  if (!key) return false;

  return XMMKV2MMKV(xmmkv)->containsKey(key);
}

XMMKVErrorCode XMMKV_SetBool(XMMKV xmmkv, const char *key, bool value) {
  // find instance
  if (!g_InstanceTable.count(xmmkv)) return XMMKV_EC_InvalidInstance;

  // get reference count and validate instance
  if (0 == g_InstanceTable[xmmkv]) {
    g_InstanceTable.erase(xmmkv);
    return XMMKV_EC_InvalidInstance;
  }

  // validate key
  if (!key) return XMMKV_EC_KeyNotFound;

  return XMMKV2MMKV(xmmkv)->set(value, key) ? XMMKV_EC_OK : XMMKV_EC_Failed;
}

XMMKVErrorCode XMMKV_GetBool(XMMKV xmmkv, const char *key, bool *result, bool def) {
  // find instance
  if (!g_InstanceTable.count(xmmkv)) return XMMKV_EC_InvalidInstance;

  // get reference count and validate instance
  if (0 == g_InstanceTable[xmmkv]) {
    g_InstanceTable.erase(xmmkv);
    return XMMKV_EC_InvalidInstance;
  }

  // validate key
  if (!key) return XMMKV_EC_KeyNotFound;

  // validate value buffer
  if (!result) return XMMKV_EC_InvalidValueBuffer;

  // get value
  bool hasValue = false;
  bool value = def;

  value = XMMKV2MMKV(xmmkv)->getBool(key, def, &hasValue);

  if (hasValue) {
    *result = value;
    return XMMKV_EC_OK;
  } else {
    return XMMKV_EC_KeyNotFound;
  }
}

XMMKVErrorCode XMMKV_SetInt32(XMMKV xmmkv, const char *key, int32_t value) {
  // find instance
  if (!g_InstanceTable.count(xmmkv)) return XMMKV_EC_InvalidInstance;

  // get reference count and validate instance
  if (0 == g_InstanceTable[xmmkv]) {
    g_InstanceTable.erase(xmmkv);
    return XMMKV_EC_InvalidInstance;
  }

  // validate key
  if (!key) return XMMKV_EC_KeyNotFound;

  return XMMKV2MMKV(xmmkv)->set(value, key) ? XMMKV_EC_OK : XMMKV_EC_Failed;
}

XMMKVErrorCode XMMKV_GetInt32(XMMKV xmmkv, const char *key, int32_t *result, int32_t def) {
  // find instance
  if (!g_InstanceTable.count(xmmkv)) return XMMKV_EC_InvalidInstance;

  // get reference count and validate instance
  if (0 == g_InstanceTable[xmmkv]) {
    g_InstanceTable.erase(xmmkv);
    return XMMKV_EC_InvalidInstance;
  }

  // validate key
  if (!key) return XMMKV_EC_KeyNotFound;

  // get value
  bool hasValue = false;
  int32_t value = def;

  value = XMMKV2MMKV(xmmkv)->getInt32(key, def, &hasValue);

  if (hasValue) {
    *result = value;
    return XMMKV_EC_OK;
  } else {
    return XMMKV_EC_KeyNotFound;
  }
}

XMMKVErrorCode XMMKV_SetUInt32(XMMKV xmmkv, const char *key, uint32_t value) {
  // find instance
  if (!g_InstanceTable.count(xmmkv)) return XMMKV_EC_InvalidInstance;

  // get reference count and validate instance
  if (0 == g_InstanceTable[xmmkv]) {
    g_InstanceTable.erase(xmmkv);
    return XMMKV_EC_InvalidInstance;
  }

  // validate key
  if (!key) return XMMKV_EC_KeyNotFound;

  return XMMKV2MMKV(xmmkv)->set(value, key) ? XMMKV_EC_OK : XMMKV_EC_Failed;
}

XMMKVErrorCode XMMKV_GetUInt32(XMMKV xmmkv, const char *key, uint32_t *result, uint32_t def) {
  // find instance
  if (!g_InstanceTable.count(xmmkv)) return XMMKV_EC_InvalidInstance;

  // get reference count and validate instance
  if (0 == g_InstanceTable[xmmkv]) {
    g_InstanceTable.erase(xmmkv);
    return XMMKV_EC_InvalidInstance;
  }

  // validate key
  if (!key) return XMMKV_EC_KeyNotFound;

  // get value
  bool hasValue = false;
  uint32_t value = def;

  value = XMMKV2MMKV(xmmkv)->getUInt32(key, def, &hasValue);

  if (hasValue) {
    *result = value;
    return XMMKV_EC_OK;
  } else {
    return XMMKV_EC_KeyNotFound;
  }
}

XMMKVErrorCode XMMKV_SetInt64(XMMKV xmmkv, const char *key, int64_t value) {
  // find instance
  if (!g_InstanceTable.count(xmmkv)) return XMMKV_EC_InvalidInstance;

  // get reference count and validate instance
  if (0 == g_InstanceTable[xmmkv]) {
    g_InstanceTable.erase(xmmkv);
    return XMMKV_EC_InvalidInstance;
  }

  // validate key
  if (!key) return XMMKV_EC_KeyNotFound;

  return XMMKV2MMKV(xmmkv)->set(value, key) ? XMMKV_EC_OK : XMMKV_EC_Failed;
}

XMMKVErrorCode XMMKV_GetInt64(XMMKV xmmkv, const char *key, int64_t *result, int64_t def) {
  // find instance
  if (!g_InstanceTable.count(xmmkv)) return XMMKV_EC_InvalidInstance;

  // get reference count and validate instance
  if (0 == g_InstanceTable[xmmkv]) {
    g_InstanceTable.erase(xmmkv);
    return XMMKV_EC_InvalidInstance;
  }

  // validate key
  if (!key) return XMMKV_EC_KeyNotFound;

  // get value
  bool hasValue = false;
  int64_t value = def;

  value = XMMKV2MMKV(xmmkv)->getInt64(key, def, &hasValue);

  if (hasValue) {
    *result = value;
    return XMMKV_EC_OK;
  } else {
    return XMMKV_EC_KeyNotFound;
  }
}

XMMKVErrorCode XMMKV_SetUInt64(XMMKV xmmkv, const char *key, uint64_t value) {
  // find instance
  if (!g_InstanceTable.count(xmmkv)) return XMMKV_EC_InvalidInstance;

  // get reference count and validate instance
  if (0 == g_InstanceTable[xmmkv]) {
    g_InstanceTable.erase(xmmkv);
    return XMMKV_EC_InvalidInstance;
  }

  // validate key
  if (!key) return XMMKV_EC_KeyNotFound;

  return XMMKV2MMKV(xmmkv)->set(value, key) ? XMMKV_EC_OK : XMMKV_EC_Failed;
}

XMMKVErrorCode XMMKV_GetUInt64(XMMKV xmmkv, const char *key, uint64_t *result, uint64_t def) {
  // find instance
  if (!g_InstanceTable.count(xmmkv)) return XMMKV_EC_InvalidInstance;

  // get reference count and validate instance
  if (0 == g_InstanceTable[xmmkv]) {
    g_InstanceTable.erase(xmmkv);
    return XMMKV_EC_InvalidInstance;
  }

  // validate key
  if (!key) return XMMKV_EC_KeyNotFound;

  // get value
  bool hasValue = false;
  uint64_t value = def;

  value = XMMKV2MMKV(xmmkv)->getUInt64(key, def, &hasValue);

  if (hasValue) {
    *result = value;
    return XMMKV_EC_OK;
  } else {
    return XMMKV_EC_KeyNotFound;
  }
}

XMMKVErrorCode XMMKV_SetFloat(XMMKV xmmkv, const char *key, float value) {
  // find instance
  if (!g_InstanceTable.count(xmmkv)) return XMMKV_EC_InvalidInstance;

  // get reference count and validate instance
  if (0 == g_InstanceTable[xmmkv]) {
    g_InstanceTable.erase(xmmkv);
    return XMMKV_EC_InvalidInstance;
  }

  // validate key
  if (!key) return XMMKV_EC_KeyNotFound;

  return XMMKV2MMKV(xmmkv)->set(value, key) ? XMMKV_EC_OK : XMMKV_EC_Failed;
}

XMMKVErrorCode XMMKV_GetFloat(XMMKV xmmkv, const char *key, float *result, float def) {
  // find instance
  if (!g_InstanceTable.count(xmmkv)) return XMMKV_EC_InvalidInstance;

  // get reference count and validate instance
  if (0 == g_InstanceTable[xmmkv]) {
    g_InstanceTable.erase(xmmkv);
    return XMMKV_EC_InvalidInstance;
  }

  // validate key
  if (!key) return XMMKV_EC_KeyNotFound;

  // get value
  bool hasValue = false;
  float value = def;

  value = XMMKV2MMKV(xmmkv)->getFloat(key, def, &hasValue);

  if (hasValue) {
    *result = value;
    return XMMKV_EC_OK;
  } else {
    return XMMKV_EC_KeyNotFound;
  }
}

XMMKVErrorCode XMMKV_SetDouble(XMMKV xmmkv, const char *key, double value) {
  // find instance
  if (!g_InstanceTable.count(xmmkv)) return XMMKV_EC_InvalidInstance;

  // get reference count and validate instance
  if (0 == g_InstanceTable[xmmkv]) {
    g_InstanceTable.erase(xmmkv);
    return XMMKV_EC_InvalidInstance;
  }

  // validate key
  if (!key) return XMMKV_EC_KeyNotFound;

  return XMMKV2MMKV(xmmkv)->set(value, key) ? XMMKV_EC_OK : XMMKV_EC_Failed;
}

XMMKVErrorCode XMMKV_GetDouble(XMMKV xmmkv, const char *key, double *result, double def) {
  // find instance
  if (!g_InstanceTable.count(xmmkv)) return XMMKV_EC_InvalidInstance;

  // get reference count and validate instance
  if (0 == g_InstanceTable[xmmkv]) {
    g_InstanceTable.erase(xmmkv);
    return XMMKV_EC_InvalidInstance;
  }

  // validate key
  if (!key) return XMMKV_EC_KeyNotFound;

  // get value
  bool hasValue = false;
  double value = def;

  value = XMMKV2MMKV(xmmkv)->getDouble(key, def, &hasValue);

  if (hasValue) {
    *result = value;
    return XMMKV_EC_OK;
  } else {
    return XMMKV_EC_KeyNotFound;
  }
}

XMMKVErrorCode XMMKV_SetBytes(XMMKV xmmkv, const char *key, const uint8_t *buf, size_t length) {
  // find instance
  if (!g_InstanceTable.count(xmmkv)) return XMMKV_EC_InvalidInstance;

  // get reference count and validate instance
  if (0 == g_InstanceTable[xmmkv]) {
    g_InstanceTable.erase(xmmkv);
    return XMMKV_EC_InvalidInstance;
  }

  // validate key
  if (!key) return XMMKV_EC_KeyNotFound;

  mmkv::MMBuffer data(reinterpret_cast<void *>(const_cast<uint8_t *>(buf)), length);
  return XMMKV2MMKV(xmmkv)->set(data, key) ? XMMKV_EC_OK : XMMKV_EC_Failed;
}

XMMKVErrorCode XMMKV_GetBytesLength(XMMKV xmmkv, const char *key, size_t *length) {
  // find instance
  if (!g_InstanceTable.count(xmmkv)) return XMMKV_EC_InvalidInstance;

  // get reference count and validate instance
  if (0 == g_InstanceTable[xmmkv]) {
    g_InstanceTable.erase(xmmkv);
    return XMMKV_EC_InvalidInstance;
  }

  // validate key
  if (!key || !(XMMKV2MMKV(xmmkv)->containsKey(key))) return XMMKV_EC_KeyNotFound;

  if (!length) return XMMKV_EC_InvalidValueBuffer;

  // get value
  auto data = XMMKV2MMKV(xmmkv)->getBytes(key);
  *length = data.length();

  return XMMKV_EC_OK;
}

XMMKVErrorCode XMMKV_GetBytes(XMMKV xmmkv, const char *key, uint8_t *buf, size_t limit, size_t *length) {
  // find instance
  if (!g_InstanceTable.count(xmmkv)) return XMMKV_EC_InvalidInstance;

  // get reference count and validate instance
  if (0 == g_InstanceTable[xmmkv]) {
    g_InstanceTable.erase(xmmkv);
    return XMMKV_EC_InvalidInstance;
  }

  // validate key
  if (!key || !XMMKV2MMKV(xmmkv)->containsKey(key)) return XMMKV_EC_KeyNotFound;

  size_t copy_len = 0;
  auto data = XMMKV2MMKV(xmmkv)->getBytes(key);

  copy_len = limit < data.length() ? limit : data.length();
  memcpy(buf, data.getPtr(), copy_len);

  if (length) *length = copy_len;

  return XMMKV_EC_OK;
}

XMMKVErrorCode XMMKV_RemoveValueForKey(XMMKV xmmkv, const char *key) {
  // find instance
  if (!g_InstanceTable.count(xmmkv)) return XMMKV_EC_InvalidInstance;

  // get reference count and validate instance
  if (0 == g_InstanceTable[xmmkv]) {
    g_InstanceTable.erase(xmmkv);
    return XMMKV_EC_InvalidInstance;
  }

  // validate key
  if (!key || !XMMKV2MMKV(xmmkv)->containsKey(key)) return XMMKV_EC_KeyNotFound;

  XMMKV2MMKV(xmmkv)->removeValueForKey(key);
  return XMMKV_EC_OK;
}

void XMMKV_ClearMemoryCache(XMMKV xmmkv) {
  // find instance
  if (!g_InstanceTable.count(xmmkv)) return;

  // get reference count and validate instance
  if (0 == g_InstanceTable[xmmkv]) {
    g_InstanceTable.erase(xmmkv);
    return;
  }

  XMMKV2MMKV(xmmkv)->clearMemoryCache();
}

void XMMKV_ClearAll(XMMKV xmmkv) {
  // find instance
  if (!g_InstanceTable.count(xmmkv)) return;

  // get reference count and validate instance
  if (0 == g_InstanceTable[xmmkv]) {
    g_InstanceTable.erase(xmmkv);
    return;
  }

  XMMKV2MMKV(xmmkv)->clearAll();
}

const char *XMMKV_MmapID(XMMKV xmmkv) {
  // find instance
  if (!g_InstanceTable.count(xmmkv)) return nullptr;

  // get reference count and validate instance
  if (0 == g_InstanceTable[xmmkv]) {
    g_InstanceTable.erase(xmmkv);
    return nullptr;
  }

  return XMMKV2MMKV(xmmkv)->mmapID().c_str();
}

const char **XMMKV_AllKeys(XMMKV xmmkv, size_t *size) {
  // find instance
  if (!g_InstanceTable.count(xmmkv) || size == nullptr) return nullptr;

  // get reference count and validate instance
  if (0 == g_InstanceTable[xmmkv]) {
    g_InstanceTable.erase(xmmkv);
    return nullptr;
  }

  g_allKeysDataArray = XMMKV2MMKV(xmmkv)->allKeys();
  g_allKeysPtrArray.clear();
  for (const auto &k : g_allKeysDataArray) {
    g_allKeysPtrArray.push_back(k.c_str());
  }

  if (g_allKeysPtrArray.empty()) {
    return nullptr;
  }
  *size = g_allKeysPtrArray.size();

  return g_allKeysPtrArray.data();
}
