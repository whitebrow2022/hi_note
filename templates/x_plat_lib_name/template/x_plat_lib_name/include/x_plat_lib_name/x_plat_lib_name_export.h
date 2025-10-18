#pragma once

#if defined(X_PLAT_LIB_NAME_COMPONENT_BUILD)
#if defined(WIN32)

#if defined(X_PLAT_LIB_NAME_IMPLEMENTATION)
#define X_PLAT_LIB_NAME_EXPORT __declspec(dllexport)
#else
#define X_PLAT_LIB_NAME_EXPORT __declspec(dllimport)
#endif  // defined(X_PLAT_LIB_NAME_IMPLEMENTATION)

#else  // defined(WIN32)
#if defined(X_PLAT_LIB_NAME_IMPLEMENTATION)
#define X_PLAT_LIB_NAME_EXPORT __attribute__((visibility("default")))
#else
#define X_PLAT_LIB_NAME_EXPORT
#endif  // defined(X_PLAT_LIB_NAME_IMPLEMENTATION)
#endif

#else  // defined(X_PLAT_LIB_NAME_COMPONENT_BUILD)
#define X_PLAT_LIB_NAME_EXPORT
#endif

#define X_PLAT_LIB_NAME_API X_PLAT_LIB_NAME_EXPORT

#define BEGIN_NAMESPACE_X_PLAT_LIB_NAME namespace x_plat_lib_name {
#define END_NAMESPACE_X_PLAT_LIB_NAME }
#define X_PLAT_LIB_NAME x_plat_lib_name
