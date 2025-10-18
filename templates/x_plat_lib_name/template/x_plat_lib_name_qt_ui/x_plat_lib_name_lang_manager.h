#pragma once

#include <string>

#include "x_plat_lib_name_base/json/json.h"

struct AppLangModel {
  std::string app_title_key;

  AUTO_SAFE_JSON_CONVERTER(AppLangModel, app_title_key);
};

class XPlatLibNameLangManager {
 public:
  static XPlatLibNameLangManager& GetInstance();

 public:
  void SetLangJson(const std::string& lang_json);
  const AppLangModel& GetLangModel() const;

 private:
  XPlatLibNameLangManager();

 private:
  std::string lang_json_;
  AppLangModel lang_model_;
};
