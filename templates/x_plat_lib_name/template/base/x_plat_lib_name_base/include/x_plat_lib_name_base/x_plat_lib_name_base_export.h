#pragma once

#if defined(X_PLAT_LIB_NAME_BASE_COMPONENT_BUILD)
#if defined(WIN32)

#if defined(X_PLAT_LIB_NAME_BASE_IMPLEMENTATION)
#define X_PLAT_LIB_NAME_BASE_EXPORT __declspec(dllexport)
#else
#define X_PLAT_LIB_NAME_BASE_EXPORT __declspec(dllimport)
#endif  // defined(X_PLAT_LIB_NAME_BASE_IMPLEMENTATION)

#else  // defined(WIN32)
#if defined(X_PLAT_LIB_NAME_BASE_IMPLEMENTATION)
#define X_PLAT_LIB_NAME_BASE_EXPORT __attribute__((visibility("default")))
#else
#define X_PLAT_LIB_NAME_BASE_EXPORT
#endif  // defined(X_PLAT_LIB_NAME_BASE_IMPLEMENTATION)
#endif

#else  // defined(X_PLAT_LIB_NAME_BASE_COMPONENT_BUILD)
#define X_PLAT_LIB_NAME_BASE_EXPORT
#endif

#define X_PLAT_LIB_NAME_BASE_API X_PLAT_LIB_NAME_BASE_EXPORT

#define BEGIN_NAMESPACE_X_PLAT_LIB_NAME_BASE namespace x_plat_lib_name_base {
#define END_NAMESPACE_X_PLAT_LIB_NAME_BASE }
#define X_PLAT_LIB_NAME_BASE x_plat_lib_name_base
