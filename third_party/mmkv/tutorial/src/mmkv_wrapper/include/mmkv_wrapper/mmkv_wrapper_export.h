#pragma once

#if defined(MMKV_WRAPPER_COMPONENT_BUILD)
#if defined(WIN32)

#if defined(MMKV_WRAPPER_IMPLEMENTATION)
#define MMKV_WRAPPER_EXPORT __declspec(dllexport)
#else
#define MMKV_WRAPPER_EXPORT __declspec(dllimport)
#endif  // defined(MMKV_WRAPPER_IMPLEMENTATION)

#else  // defined(WIN32)
#if defined(MMKV_WRAPPER_IMPLEMENTATION)
#define MMKV_WRAPPER_EXPORT __attribute__((visibility("default")))
#else
#define MMKV_WRAPPER_EXPORT
#endif  // defined(MMKV_WRAPPER_IMPLEMENTATION)
#endif

#else  // defined(MMKV_WRAPPER_COMPONENT_BUILD)
#define MMKV_WRAPPER_EXPORT
#endif

#define MMKV_WRAPPER_API MMKV_WRAPPER_EXPORT

#define BEGIN_NAMESPACE_MMKV_WRAPPER namespace mmkv_wrapper {
#define END_NAMESPACE_MMKV_WRAPPER }
#define MMKV_WRAPPER mmkv_wrapper
