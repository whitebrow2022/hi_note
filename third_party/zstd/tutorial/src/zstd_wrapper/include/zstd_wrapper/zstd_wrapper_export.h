#pragma once

#if defined(ZSTD_WRAPPER_COMPONENT_BUILD)
#if defined(WIN32)

#if defined(ZSTD_WRAPPER_IMPLEMENTATION)
#define ZSTD_WRAPPER_EXPORT __declspec(dllexport)
#else
#define ZSTD_WRAPPER_EXPORT __declspec(dllimport)
#endif  // defined(ZSTD_WRAPPER_IMPLEMENTATION)

#else  // defined(WIN32)
#if defined(ZSTD_WRAPPER_IMPLEMENTATION)
#define ZSTD_WRAPPER_EXPORT __attribute__((visibility("default")))
#else
#define ZSTD_WRAPPER_EXPORT
#endif  // defined(ZSTD_WRAPPER_IMPLEMENTATION)
#endif

#else  // defined(ZSTD_WRAPPER_COMPONENT_BUILD)
#define ZSTD_WRAPPER_EXPORT
#endif

#define ZSTD_WRAPPER_API ZSTD_WRAPPER_EXPORT

#define BEGIN_NAMESPACE_ZSTD_WRAPPER namespace zstd_wrapper {
#define END_NAMESPACE_ZSTD_WRAPPER }
#define ZSTD_WRAPPER zstd_wrapper
