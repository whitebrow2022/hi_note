#pragma once

#if defined(ZLIB_WRAPPER_COMPONENT_BUILD)
#if defined(WIN32)

#if defined(ZLIB_WRAPPER_IMPLEMENTATION)
#define ZLIB_WRAPPER_EXPORT __declspec(dllexport)
#else
#define ZLIB_WRAPPER_EXPORT __declspec(dllimport)
#endif  // defined(ZLIB_WRAPPER_IMPLEMENTATION)

#else  // defined(WIN32)
#if defined(ZLIB_WRAPPER_IMPLEMENTATION)
#define ZLIB_WRAPPER_EXPORT __attribute__((visibility("default")))
#else
#define ZLIB_WRAPPER_EXPORT
#endif  // defined(ZLIB_WRAPPER_IMPLEMENTATION)
#endif

#else  // defined(ZLIB_WRAPPER_COMPONENT_BUILD)
#define ZLIB_WRAPPER_EXPORT
#endif

#define ZLIB_WRAPPER_API ZLIB_WRAPPER_EXPORT

#define BEGIN_NAMESPACE_ZLIB_WRAPPER namespace zlib_wrapper {
#define END_NAMESPACE_ZLIB_WRAPPER }
#define ZLIB_WRAPPER zlib_wrapper
