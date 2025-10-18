#pragma once

#if defined(X_PLAT_LIB_NAME_UI_COMPONENT_BUILD)
#if defined(WIN32)

#if defined(X_PLAT_LIB_NAME_UI_IMPLEMENTATION)
#define X_PLAT_LIB_NAME_UI_EXPORT __declspec(dllexport)
#else
#define X_PLAT_LIB_NAME_UI_EXPORT __declspec(dllimport)
#endif  // defined(X_PLAT_LIB_NAME_UI_IMPLEMENTATION)

#else  // defined(WIN32)
#if defined(X_PLAT_LIB_NAME_UI_IMPLEMENTATION)
#define X_PLAT_LIB_NAME_UI_EXPORT __attribute__((visibility("default")))
#else
#define X_PLAT_LIB_NAME_UI_EXPORT
#endif  // defined(X_PLAT_LIB_NAME_UI_IMPLEMENTATION)
#endif

#else  // defined(X_PLAT_LIB_NAME_UI_COMPONENT_BUILD)
#define X_PLAT_LIB_NAME_UI_EXPORT
#endif

#define X_PLAT_LIB_NAME_UI_API X_PLAT_LIB_NAME_UI_EXPORT
