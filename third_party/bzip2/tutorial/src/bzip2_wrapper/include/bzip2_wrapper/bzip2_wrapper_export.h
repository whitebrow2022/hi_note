#pragma once

#if defined(BZIP2_WRAPPER_COMPONENT_BUILD)
#if defined(WIN32)

#if defined(BZIP2_WRAPPER_IMPLEMENTATION)
#define BZIP2_WRAPPER_EXPORT __declspec(dllexport)
#else
#define BZIP2_WRAPPER_EXPORT __declspec(dllimport)
#endif  // defined(BZIP2_WRAPPER_IMPLEMENTATION)

#else  // defined(WIN32)
#if defined(BZIP2_WRAPPER_IMPLEMENTATION)
#define BZIP2_WRAPPER_EXPORT __attribute__((visibility("default")))
#else
#define BZIP2_WRAPPER_EXPORT
#endif  // defined(BZIP2_WRAPPER_IMPLEMENTATION)
#endif

#else  // defined(BZIP2_WRAPPER_COMPONENT_BUILD)
#define BZIP2_WRAPPER_EXPORT
#endif

#define BZIP2_WRAPPER_API BZIP2_WRAPPER_EXPORT

#define BEGIN_NAMESPACE_BZIP2_WRAPPER namespace bzip2_wrapper {
#define END_NAMESPACE_BZIP2_WRAPPER }
#define BZIP2_WRAPPER bzip2_wrapper
