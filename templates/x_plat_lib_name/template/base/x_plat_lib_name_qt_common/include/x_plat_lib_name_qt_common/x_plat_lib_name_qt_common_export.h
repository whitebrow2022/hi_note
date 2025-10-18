#pragma once

#if defined(X_PLAT_LIB_NAME_QT_COMMON_COMPONENT_BUILD)
#if defined(WIN32)

#if defined(X_PLAT_LIB_NAME_QT_COMMON_IMPLEMENTATION)
#define X_PLAT_LIB_NAME_QT_COMMON_EXPORT __declspec(dllexport)
#else
#define X_PLAT_LIB_NAME_QT_COMMON_EXPORT __declspec(dllimport)
#endif  // defined(X_PLAT_LIB_NAME_QT_COMMON_IMPLEMENTATION)

#else  // defined(WIN32)
#if defined(X_PLAT_LIB_NAME_QT_COMMON_IMPLEMENTATION)
#define X_PLAT_LIB_NAME_QT_COMMON_EXPORT __attribute__((visibility("default")))
#else
#define X_PLAT_LIB_NAME_QT_COMMON_EXPORT
#endif  // defined(X_PLAT_LIB_NAME_QT_COMMON_IMPLEMENTATION)
#endif

#else  // defined(X_PLAT_LIB_NAME_QT_COMMON_COMPONENT_BUILD)
#define X_PLAT_LIB_NAME_QT_COMMON_EXPORT
#endif

#define X_PLAT_LIB_NAME_QT_COMMON_API X_PLAT_LIB_NAME_QT_COMMON_EXPORT

#define BEGIN_NAMESPACE_X_PLAT_LIB_NAME_QT_COMMON namespace x_plat_lib_name_qt_common {
#define END_NAMESPACE_X_PLAT_LIB_NAME_QT_COMMON }
#define X_PLAT_LIB_NAME_QT_COMMON x_plat_lib_name_qt_common
