#include "x_plat_lib_name_lang_manager.h"

XPlatLibNameLangManager& XPlatLibNameLangManager::GetInstance() {
  static XPlatLibNameLangManager lang_manager;
  return lang_manager;
}

void XPlatLibNameLangManager::SetLangJson(const std::string& lang_json) {
  lang_json_ = lang_json;

  auto json = SafeJson::Parse(lang_json_);
  json.template get_to<AppLangModel>(lang_model_);
}

const AppLangModel& XPlatLibNameLangManager::GetLangModel() const { return lang_model_; }

XPlatLibNameLangManager::XPlatLibNameLangManager() {}
