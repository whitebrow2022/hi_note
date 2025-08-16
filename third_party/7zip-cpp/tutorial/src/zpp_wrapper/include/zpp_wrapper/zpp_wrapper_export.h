#pragma once

#if defined(ZPP_WRAPPER_COMPONENT_BUILD)
#if defined(WIN32)

#if defined(ZPP_WRAPPER_IMPLEMENTATION)
#define ZPP_WRAPPER_EXPORT __declspec(dllexport)
#else
#define ZPP_WRAPPER_EXPORT __declspec(dllimport)
#endif  // defined(ZPP_WRAPPER_IMPLEMENTATION)

#else  // defined(WIN32)
#if defined(ZPP_WRAPPER_IMPLEMENTATION)
#define ZPP_WRAPPER_EXPORT __attribute__((visibility("default")))
#else
#define ZPP_WRAPPER_EXPORT
#endif  // defined(ZPP_WRAPPER_IMPLEMENTATION)
#endif

#else  // defined(ZPP_WRAPPER_COMPONENT_BUILD)
#define ZPP_WRAPPER_EXPORT
#endif

#define ZPP_WRAPPER_API ZPP_WRAPPER_EXPORT

#define BEGIN_NAMESPACE_ZPP_WRAPPER namespace zpp_wrapper {
#define END_NAMESPACE_ZPP_WRAPPER }
#define ZPP_WRAPPER zpp_wrapper
