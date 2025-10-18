#pragma once

#if defined(X_PLAT_LIB_NAME_HOOK_COMPONENT_BUILD)
#if defined(WIN32)

#if defined(X_PLAT_LIB_NAME_HOOK_IMPLEMENTATION)
#define X_PLAT_LIB_NAME_HOOK_EXPORT __declspec(dllexport)
#else
#define X_PLAT_LIB_NAME_HOOK_EXPORT __declspec(dllimport)
#endif  // defined(X_PLAT_LIB_NAME_HOOK_IMPLEMENTATION)

#else  // defined(WIN32)
#if defined(X_PLAT_LIB_NAME_HOOK_IMPLEMENTATION)
#define X_PLAT_LIB_NAME_HOOK_EXPORT __attribute__((visibility("default")))
#else
#define X_PLAT_LIB_NAME_HOOK_EXPORT
#endif  // defined(X_PLAT_LIB_NAME_HOOK_IMPLEMENTATION)
#endif

#else  // defined(X_PLAT_LIB_NAME_HOOK_COMPONENT_BUILD)
#define X_PLAT_LIB_NAME_HOOK_EXPORT
#endif

#define X_PLAT_LIB_NAME_HOOK_API X_PLAT_LIB_NAME_HOOK_EXPORT

#define BEGIN_NAMESPACE_X_PLAT_LIB_NAME_HOOK namespace x_plat_lib_name_hook {
#define END_NAMESPACE_X_PLAT_LIB_NAME_HOOK }
#define X_PLAT_LIB_NAME_HOOK x_plat_lib_name_hook
