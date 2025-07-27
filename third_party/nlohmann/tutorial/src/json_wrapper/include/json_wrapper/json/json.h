#pragma once

#include "json_wrapper/json_wrapper_export.h"

// stl headers
#include <iostream>
#include <string>
#include <vector>

// json
#include "nlohmann/json.hpp"

BEGIN_NAMESPACE_NLOHMANN_JSON_WRAPPER

struct Safe {
  const nlohmann::json& m_val;
  explicit Safe(const nlohmann::json& v) : m_val(v) {}

  std::string Dump() {
    try {
      return m_val.dump();
    } catch (const std::exception& e) {
      std::cerr << e.what();
      return std::string();
    }
  }

  static nlohmann::json Parse(const std::string& s) {
    try {
      return nlohmann::json::parse(s);
    } catch (const std::exception& e) {
      std::cerr << e.what();
      return nlohmann::json();
    }
  }

  static nlohmann::json Parse(const std::vector<uint8_t>& d) { return nlohmann::json::parse(d, nullptr, false); }
};

END_NAMESPACE_NLOHMANN_JSON_WRAPPER

using SafeJson = NLOHMANN_JSON_WRAPPER::Safe;

#define SAFE_JSON_FROM_WITH_DEFAULT(v1)                                              \
  try {                                                                              \
    if (nlohmann_json_j.is_object()) {                                               \
      nlohmann_json_t.v1 = nlohmann_json_j.value(#v1, nlohmann_json_default_obj.v1); \
    } else {                                                                         \
      nlohmann_json_t.v1 = nlohmann_json_default_obj.v1;                             \
    }                                                                                \
  } catch (const std::exception& e) {                                                \
    std::cerr << e.what();                                                           \
    nlohmann_json_t.v1 = nlohmann_json_default_obj.v1;                               \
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
