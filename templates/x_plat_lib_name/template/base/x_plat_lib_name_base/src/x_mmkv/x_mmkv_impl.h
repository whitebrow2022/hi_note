#pragma once

#include <stddef.h>
#include <stdint.h>

enum XMMKVMode { XMMKV_MODE_SINGLE_PROCESS = 1 << 0, XMMKV_MODE_MULTI_PROCESS = 1 << 1 };

enum XMMKVLogLevel {
  XMMKV_LL_Debug = 0,
  XMMKV_LL_Info = 1,
  XMMKV_LL_Warning,
  XMMKV_LL_Error,
  XMMKV_LL_None,
};

enum XMMKVErrorCode {
  XMMKV_EC_OK = 0,
  XMMKV_EC_Failed,
  XMMKV_EC_InvalidInstance,
  XMMKV_EC_KeyNotFound,
  XMMKV_EC_InvalidValueBuffer,
};

typedef void (*XMMKV_LogHandler)(XMMKVLogLevel level, const char *file, int line, const char *function,
                                 const char *message);

typedef void *XMMKV;

bool XMMKV_Initialize(const char *root, XMMKVLogLevel logLvl, XMMKV_LogHandler *logHandler);

void XMMKV_Finalize();

const char *XMMKV_GetRoot();

XMMKV XMMKV_DefaultInstance(const char *cryptKey, bool multipleProcess);

XMMKV XMMKV_GetInstance(const char *kvId, const char *cryptKey, const char *rootPath, bool multipleProcess);

void XMMKV_Close(XMMKV xmmkv);

const void XMMKV_Sync(XMMKV xmmkv, bool sync);

bool XMMKV_Contains(XMMKV xmmkv, const char *key);

XMMKVErrorCode XMMKV_SetBool(XMMKV xmmkv, const char *key, bool value);

XMMKVErrorCode XMMKV_GetBool(XMMKV xmmkv, const char *key, bool *result, bool def);

XMMKVErrorCode XMMKV_SetInt32(XMMKV xmmkv, const char *key, int32_t value);

XMMKVErrorCode XMMKV_GetInt32(XMMKV xmmkv, const char *key, int32_t *result, int32_t def);

XMMKVErrorCode XMMKV_SetUInt32(XMMKV xmmkv, const char *key, uint32_t value);

XMMKVErrorCode XMMKV_GetUInt32(XMMKV xmmkv, const char *key, uint32_t *result, uint32_t def);

XMMKVErrorCode XMMKV_SetInt64(XMMKV xmmkv, const char *key, int64_t value);

XMMKVErrorCode XMMKV_GetInt64(XMMKV xmmkv, const char *key, int64_t *result, int64_t def);

XMMKVErrorCode XMMKV_SetUInt64(XMMKV xmmkv, const char *key, uint64_t value);

XMMKVErrorCode XMMKV_GetUInt64(XMMKV xmmkv, const char *key, uint64_t *result, uint64_t def);

XMMKVErrorCode XMMKV_SetFloat(XMMKV xmmkv, const char *key, float value);

XMMKVErrorCode XMMKV_GetFloat(XMMKV xmmkv, const char *key, float *result, float def);

XMMKVErrorCode XMMKV_SetDouble(XMMKV xmmkv, const char *key, double value);

XMMKVErrorCode XMMKV_GetDouble(XMMKV xmmkv, const char *key, double *result, double def);

XMMKVErrorCode XMMKV_SetBytes(XMMKV xmmkv, const char *key, const uint8_t *buf, size_t length);

XMMKVErrorCode XMMKV_GetBytesLength(XMMKV xmmkv, const char *key, size_t *length);

XMMKVErrorCode XMMKV_GetBytes(XMMKV xmmkv, const char *key, uint8_t *buf, size_t limit, size_t *length);

XMMKVErrorCode XMMKV_RemoveValueForKey(XMMKV xmmkv, const char *key);

void XMMKV_ClearMemoryCache(XMMKV xmmkv);

void XMMKV_ClearAll(XMMKV xmmkv);

const char *XMMKV_MmapID(XMMKV xmmkv);

const char **XMMKV_AllKeys(XMMKV xmmkv, size_t *size);
