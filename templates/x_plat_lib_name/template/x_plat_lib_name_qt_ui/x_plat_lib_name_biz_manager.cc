#include "x_plat_lib_name_biz_manager.h"

#include <mutex>

namespace {
XPlatLibNameBizManager* biz_manager = nullptr;
std::mutex biz_manager_mutex;
}  // namespace

XPlatLibNameBizManager& XPlatLibNameBizManager::GetInstance() {
  if (biz_manager == nullptr) {
    std::lock_guard<std::mutex> lock(biz_manager_mutex);
    if (biz_manager == nullptr) {
      biz_manager = new XPlatLibNameBizManager();
    }
  }
  return *biz_manager;
}

void XPlatLibNameBizManager::SetBizJson(const std::string& biz_json) { biz_json_ = biz_json; }

XPlatLibNameBizManager::XPlatLibNameBizManager() {}
