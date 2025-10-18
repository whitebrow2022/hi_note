#pragma once

#include "x_plat_lib_name_base/x_plat_lib_name_base_export.h"

// stl headers
#include <string>
#include <vector>

// json
#include "nlohmann/json.hpp"

// x_plat_lib_name_base
#include "x_plat_lib_name_base/log/logger.h"

#define BEGIN_NAMESPACE_X_JSON BEGIN_NAMESPACE_X_PLAT_LIB_NAME_BASE namespace x_json {
#define END_NAMESPACE_X_JSON \
  }                          \
  END_NAMESPACE_X_PLAT_LIB_NAME_BASE
#define X_JSON X_PLAT_LIB_NAME_BASE::x_json

BEGIN_NAMESPACE_X_JSON

using Value = nlohmann::json;

/// <summary>
///
/// </summary>
struct Safe {
  const X_JSON::Value& m_val;
  explicit Safe(const X_JSON::Value& v) : m_val(v) {}

  std::string Dump() {
    try {
      return m_val.dump();
    } catch (const std::exception& e) {
      LOG_ERROR() << "Failed to dump json:" << e.what();
      return std::string();
    }
  }

  static X_JSON::Value Parse(const std::string& s) {
    try {
      return X_JSON::Value::parse(s);
    } catch (const std::exception& e) {
      LOG_ERROR() << "Failed to parse json:" << e.what();
      return X_JSON::Value();
    }
  }

  static X_JSON::Value Parse(const std::vector<uint8_t>& d) { return X_JSON::Value::parse(d, nullptr, false); }
};

END_NAMESPACE_X_JSON

using SafeJson = X_JSON::Safe;

#define SAFE_JSON_FROM_WITH_DEFAULT(v1)                                                                \
  try {                                                                                                \
    if (nlohmann_json_j.is_object()) {                                                                 \
      nlohmann_json_t.v1 = nlohmann_json_j.value(#v1, nlohmann_json_default_obj.v1);                   \
    } else {                                                                                           \
      nlohmann_json_t.v1 = nlohmann_json_default_obj.v1;                                               \
    }                                                                                                  \
  } catch (const std::exception& e) {                                                                  \
    LOG_DEBUG() << "Failed to convert value of [" << #v1 << "] from json to type, error:" << e.what(); \
    nlohmann_json_t.v1 = nlohmann_json_default_obj.v1;                                                 \
  }

#define AUTO_SAFE_JSON_CONVERTER(Type, ...)                                             \
  friend void to_json(nlohmann::json& nlohmann_json_j, const Type& nlohmann_json_t) {   \
    NLOHMANN_JSON_EXPAND(NLOHMANN_JSON_PASTE(NLOHMANN_JSON_TO, __VA_ARGS__))            \
  }                                                                                     \
  friend void from_json(const nlohmann::json& nlohmann_json_j, Type& nlohmann_json_t) { \
    const Type nlohmann_json_default_obj{};                                             \
    NLOHMANN_JSON_EXPAND(NLOHMANN_JSON_PASTE(SAFE_JSON_FROM_WITH_DEFAULT, __VA_ARGS__)) \
  }

// disable all unsafe converters
#undef NLOHMANN_DEFINE_TYPE_INTRUSIVE
#undef NLOHMANN_DEFINE_TYPE_INTRUSIVE_WITH_DEFAULT
#undef NLOHMANN_DEFINE_TYPE_INTRUSIVE_ONLY_SERIALIZE
#undef NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE
#undef NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE_WITH_DEFAULT
#undef NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE_ONLY_SERIALIZE
