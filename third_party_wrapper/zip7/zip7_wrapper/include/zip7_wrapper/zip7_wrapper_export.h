#pragma once

#if defined(ZIP7_WRAPPER_COMPONENT_BUILD)
#if defined(WIN32)

#if defined(ZIP7_WRAPPER_IMPLEMENTATION)
#define ZIP7_WRAPPER_EXPORT __declspec(dllexport)
#else
#define ZIP7_WRAPPER_EXPORT __declspec(dllimport)
#endif  // defined(ZIP7_WRAPPER_IMPLEMENTATION)

#else  // defined(WIN32)
#if defined(ZIP7_WRAPPER_IMPLEMENTATION)
#define ZIP7_WRAPPER_EXPORT __attribute__((visibility("default")))
#else
#define ZIP7_WRAPPER_EXPORT
#endif  // defined(ZIP7_WRAPPER_IMPLEMENTATION)
#endif

#else  // defined(ZIP7_WRAPPER_COMPONENT_BUILD)
#define ZIP7_WRAPPER_EXPORT
#endif

#define ZIP7_WRAPPER_API ZIP7_WRAPPER_EXPORT

#define BEGIN_NAMESPACE_ZIP7_WRAPPER namespace zip7_wrapper {
#define END_NAMESPACE_ZIP7_WRAPPER }
#define ZIP7_WRAPPER zip7_wrapper
