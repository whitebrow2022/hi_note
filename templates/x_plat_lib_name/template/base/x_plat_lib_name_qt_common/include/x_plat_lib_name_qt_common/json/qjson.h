#pragma once

#include "x_plat_lib_name_base/json/json.h"

// qt headers
#include <QHash>
#include <QString>

// base
#include "x_plat_lib_name_base/log/logger.h"

inline void to_json(nlohmann::json& j, const QString& q) { j = nlohmann::json(q.toStdString()); }  // NOLINT

inline void from_json(const nlohmann::json& j, QString& q) {  // NOLINT
  q = QString::fromStdString(j.get<std::string>());
}

struct QSafeJson {
  const X_JSON::Value& m_val;
  explicit QSafeJson(const X_JSON::Value& v) : m_val(v) {}

  QString Dump() {
    try {
      return QString::fromStdString(m_val.dump());
    } catch (const std::exception& e) {
      LOG_ERROR() << "Failed to dump json:" << e.what();
      return "";
    }
  }

  static X_JSON::Value Parse(const QString& s) {
    try {
      return X_JSON::Value::parse(s.toStdString());
    } catch (const std::exception& e) {
      LOG_ERROR() << "Failed to parse json:" << e.what();
      return X_JSON::Value();
    }
  }
};

#define QT_SAFE_JSON_FROM_WITH_DEFAULT(v1)                                                             \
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

#define QT_AUTO_SAFE_JSON_CONVERTER(Type, ...)                                             \
  friend void to_json(nlohmann::json& nlohmann_json_j, const Type& nlohmann_json_t) {      \
    NLOHMANN_JSON_EXPAND(NLOHMANN_JSON_PASTE(NLOHMANN_JSON_TO, __VA_ARGS__))               \
  }                                                                                        \
  friend void from_json(const nlohmann::json& nlohmann_json_j, Type& nlohmann_json_t) {    \
    const Type nlohmann_json_default_obj{};                                                \
    NLOHMANN_JSON_EXPAND(NLOHMANN_JSON_PASTE(QT_SAFE_JSON_FROM_WITH_DEFAULT, __VA_ARGS__)) \
  }
