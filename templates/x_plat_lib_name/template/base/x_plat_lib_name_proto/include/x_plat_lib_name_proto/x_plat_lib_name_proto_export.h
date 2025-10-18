#pragma once

#if defined(X_PLAT_LIB_NAME_PROTO_COMPONENT_BUILD)
#if defined(WIN32)

#if defined(X_PLAT_LIB_NAME_PROTO_IMPLEMENTATION)
#define X_PLAT_LIB_NAME_PROTO_EXPORT __declspec(dllexport)
#else
#define X_PLAT_LIB_NAME_PROTO_EXPORT __declspec(dllimport)
#endif  // defined(X_PLAT_LIB_NAME_PROTO_IMPLEMENTATION)

#else  // defined(WIN32)
#if defined(X_PLAT_LIB_NAME_PROTO_IMPLEMENTATION)
#define X_PLAT_LIB_NAME_PROTO_EXPORT __attribute__((visibility("default")))
#else
#define X_PLAT_LIB_NAME_PROTO_EXPORT
#endif  // defined(X_PLAT_LIB_NAME_PROTO_IMPLEMENTATION)
#endif

#else  // defined(X_PLAT_LIB_NAME_PROTO_COMPONENT_BUILD)
#define X_PLAT_LIB_NAME_PROTO_EXPORT
#endif

#define X_PLAT_LIB_NAME_PROTO_API X_PLAT_LIB_NAME_PROTO_EXPORT

#define BEGIN_NAMESPACE_X_PLAT_LIB_NAME_PROTO namespace x_plat_lib_name_proto {
#define END_NAMESPACE_X_PLAT_LIB_NAME_PROTO }
#define X_PLAT_LIB_NAME_PROTO x_plat_lib_name_proto
