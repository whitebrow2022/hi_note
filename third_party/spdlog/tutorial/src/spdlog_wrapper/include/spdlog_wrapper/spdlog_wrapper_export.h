#pragma once

#if defined(SPDLOG_WRAPPER_COMPONENT_BUILD)
#if defined(WIN32)

#if defined(SPDLOG_WRAPPER_IMPLEMENTATION)
#define SPDLOG_WRAPPER_EXPORT __declspec(dllexport)
#else
#define SPDLOG_WRAPPER_EXPORT __declspec(dllimport)
#endif  // defined(SPDLOG_WRAPPER_IMPLEMENTATION)

#else  // defined(WIN32)
#if defined(SPDLOG_WRAPPER_IMPLEMENTATION)
#define SPDLOG_WRAPPER_EXPORT __attribute__((visibility("default")))
#else
#define SPDLOG_WRAPPER_EXPORT
#endif  // defined(SPDLOG_WRAPPER_IMPLEMENTATION)
#endif

#else  // defined(SPDLOG_WRAPPER_COMPONENT_BUILD)
#define SPDLOG_WRAPPER_EXPORT
#endif

#define SPDLOG_WRAPPER_API SPDLOG_WRAPPER_EXPORT

#define BEGIN_NAMESPACE_SPDLOG_WRAPPER namespace spdlog_wrapper {
#define END_NAMESPACE_SPDLOG_WRAPPER }
#define SPDLOG_WRAPPER spdlog_wrapper
