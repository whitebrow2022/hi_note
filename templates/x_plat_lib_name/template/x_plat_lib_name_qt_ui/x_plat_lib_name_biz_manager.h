#pragma once

#include <string>

#include "x_plat_lib_name_base/json/json.h"

class XPlatLibNameBizManager {
 public:
  static XPlatLibNameBizManager& GetInstance();

 public:
  void SetBizJson(const std::string& biz_json);

 private:
  XPlatLibNameBizManager();

 private:
  std::string biz_json_;
};
