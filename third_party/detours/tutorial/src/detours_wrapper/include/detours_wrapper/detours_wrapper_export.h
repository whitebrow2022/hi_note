#pragma once

#if defined(DETOURS_WRAPPER_COMPONENT_BUILD)
#if defined(WIN32)

#if defined(DETOURS_WRAPPER_IMPLEMENTATION)
#define DETOURS_WRAPPER_EXPORT __declspec(dllexport)
#else
#define DETOURS_WRAPPER_EXPORT __declspec(dllimport)
#endif  // defined(DETOURS_WRAPPER_IMPLEMENTATION)

#else  // defined(WIN32)
#if defined(DETOURS_WRAPPER_IMPLEMENTATION)
#define DETOURS_WRAPPER_EXPORT __attribute__((visibility("default")))
#else
#define DETOURS_WRAPPER_EXPORT
#endif  // defined(DETOURS_WRAPPER_IMPLEMENTATION)
#endif

#else  // defined(DETOURS_WRAPPER_COMPONENT_BUILD)
#define DETOURS_WRAPPER_EXPORT
#endif

#define DETOURS_WRAPPER_API DETOURS_WRAPPER_EXPORT

#define BEGIN_NAMESPACE_DETOURS_WRAPPER namespace detours_wrapper {
#define END_NAMESPACE_DETOURS_WRAPPER }
#define DETOURS_WRAPPER detours_wrapper
