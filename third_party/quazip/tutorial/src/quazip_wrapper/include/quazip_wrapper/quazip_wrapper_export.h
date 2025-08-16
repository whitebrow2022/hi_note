#pragma once

#if defined(QUAZIP_WRAPPER_COMPONENT_BUILD)
#if defined(WIN32)

#if defined(QUAZIP_WRAPPER_IMPLEMENTATION)
#define QUAZIP_WRAPPER_EXPORT __declspec(dllexport)
#else
#define QUAZIP_WRAPPER_EXPORT __declspec(dllimport)
#endif  // defined(QUAZIP_WRAPPER_IMPLEMENTATION)

#else  // defined(WIN32)
#if defined(QUAZIP_WRAPPER_IMPLEMENTATION)
#define QUAZIP_WRAPPER_EXPORT __attribute__((visibility("default")))
#else
#define QUAZIP_WRAPPER_EXPORT
#endif  // defined(QUAZIP_WRAPPER_IMPLEMENTATION)
#endif

#else  // defined(QUAZIP_WRAPPER_COMPONENT_BUILD)
#define QUAZIP_WRAPPER_EXPORT
#endif

#define QUAZIP_WRAPPER_API QUAZIP_WRAPPER_EXPORT

#define BEGIN_NAMESPACE_QUAZIP_WRAPPER namespace quazip_wrapper {
#define END_NAMESPACE_QUAZIP_WRAPPER }
#define QUAZIP_WRAPPER quazip_wrapper
