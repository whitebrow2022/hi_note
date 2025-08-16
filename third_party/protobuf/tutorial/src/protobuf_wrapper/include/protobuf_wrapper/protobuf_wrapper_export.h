#pragma once

#if defined(PROTOBUF_WRAPPER_COMPONENT_BUILD)
#if defined(WIN32)

#if defined(PROTOBUF_WRAPPER_IMPLEMENTATION)
#define PROTOBUF_WRAPPER_EXPORT __declspec(dllexport)
#else
#define PROTOBUF_WRAPPER_EXPORT __declspec(dllimport)
#endif  // defined(PROTOBUF_WRAPPER_IMPLEMENTATION)

#else  // defined(WIN32)
#if defined(PROTOBUF_WRAPPER_IMPLEMENTATION)
#define PROTOBUF_WRAPPER_EXPORT __attribute__((visibility("default")))
#else
#define PROTOBUF_WRAPPER_EXPORT
#endif  // defined(PROTOBUF_WRAPPER_IMPLEMENTATION)
#endif

#else  // defined(PROTOBUF_WRAPPER_COMPONENT_BUILD)
#define PROTOBUF_WRAPPER_EXPORT
#endif

#define PROTOBUF_WRAPPER_API PROTOBUF_WRAPPER_EXPORT

#define BEGIN_NAMESPACE_PROTOBUF_WRAPPER namespace protobuf_wrapper {
#define END_NAMESPACE_PROTOBUF_WRAPPER }
#define PROTOBUF_WRAPPER protobuf_wrapper
