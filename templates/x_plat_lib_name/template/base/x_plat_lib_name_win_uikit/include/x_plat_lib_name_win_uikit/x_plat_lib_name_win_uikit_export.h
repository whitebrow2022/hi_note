#pragma once

#if defined(X_PLAT_LIB_NAME_WIN_UIKIT_COMPONENT_BUILD)
#if defined(WIN32)

#if defined(X_PLAT_LIB_NAME_WIN_UIKIT_IMPLEMENTATION)
#define X_PLAT_LIB_NAME_WIN_UIKIT_EXPORT __declspec(dllexport)
#else
#define X_PLAT_LIB_NAME_WIN_UIKIT_EXPORT __declspec(dllimport)
#endif  // defined(X_PLAT_LIB_NAME_WIN_UIKIT_IMPLEMENTATION)

#else  // defined(WIN32)
#if defined(X_PLAT_LIB_NAME_WIN_UIKIT_IMPLEMENTATION)
#define X_PLAT_LIB_NAME_WIN_UIKIT_EXPORT __attribute__((visibility("default")))
#else
#define X_PLAT_LIB_NAME_WIN_UIKIT_EXPORT
#endif  // defined(X_PLAT_LIB_NAME_WIN_UIKIT_IMPLEMENTATION)
#endif

#else  // defined(X_PLAT_LIB_NAME_WIN_UIKIT_COMPONENT_BUILD)
#define X_PLAT_LIB_NAME_WIN_UIKIT_EXPORT
#endif

#define X_PLAT_LIB_NAME_WIN_UIKIT_API X_PLAT_LIB_NAME_WIN_UIKIT_EXPORT

#define BEGIN_NAMESPACE_X_PLAT_LIB_NAME_WIN_UIKIT namespace x_plat_lib_name_win_uikit {
#define END_NAMESPACE_X_PLAT_LIB_NAME_WIN_UIKIT }
#define X_PLAT_LIB_NAME_WIN_UIKIT x_plat_lib_name_win_uikit
