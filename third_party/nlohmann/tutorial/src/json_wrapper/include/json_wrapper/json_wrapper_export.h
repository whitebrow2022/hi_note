#pragma once

#if defined(NLOHMANN_JSON_WRAPPER_COMPONENT_BUILD)
#if defined(WIN32)

#if defined(NLOHMANN_JSON_WRAPPER_IMPLEMENTATION)
#define NLOHMANN_JSON_WRAPPER_EXPORT __declspec(dllexport)
#else
#define NLOHMANN_JSON_WRAPPER_EXPORT __declspec(dllimport)
#endif  // defined(NLOHMANN_JSON_WRAPPER_IMPLEMENTATION)

#else  // defined(WIN32)
#if defined(NLOHMANN_JSON_WRAPPER_IMPLEMENTATION)
#define NLOHMANN_JSON_WRAPPER_EXPORT __attribute__((visibility("default")))
#else
#define NLOHMANN_JSON_WRAPPER_EXPORT
#endif  // defined(NLOHMANN_JSON_WRAPPER_IMPLEMENTATION)
#endif

#else  // defined(NLOHMANN_JSON_WRAPPER_COMPONENT_BUILD)
#define NLOHMANN_JSON_WRAPPER_EXPORT
#endif

#define NLOHMANN_JSON_WRAPPER_API NLOHMANN_JSON_WRAPPER_EXPORT

#define BEGIN_NAMESPACE_NLOHMANN_JSON_WRAPPER namespace json_wrapper {
#define END_NAMESPACE_NLOHMANN_JSON_WRAPPER }
#define NLOHMANN_JSON_WRAPPER json_wrapper
