#include "x_plat_lib_name_win_uikit/dui_window_finder.h"

//
#include "dui_window_finder_impl.h"

BEGIN_NAMESPACE_X_PLAT_LIB_NAME_WIN_UIKIT

DuiWindowFinder::DuiWindowFinder() : impl_(new DuiWindowFinder::Impl(this)) {}
DuiWindowFinder::~DuiWindowFinder() {
  if (impl_) {
    delete impl_;
    impl_ = nullptr;
  }
}

void DuiWindowFinder::SetReqInfo(const DuiWindowFinder::ReqInfo& req) {
  if (impl_) {
    impl_->SetReqInfo(req);
  }
}
int DuiWindowFinder::Exec() {
  if (impl_) {
    return impl_->Exec();
  }
  return DuiWindowFinder::kRejected;
}
DuiWindowFinder::RespInfo DuiWindowFinder::GetRespInfo() {
  DuiWindowFinder::RespInfo resp_info;
  if (impl_) {
    resp_info = impl_->GetRespInfo();
  }
  return resp_info;
}
void DuiWindowFinder::SetMoreStatusInfo(const std::wstring& more_status_info) {
  if (impl_) {
    impl_->SetMoreStatusInfo(more_status_info);
  }
}
void DuiWindowFinder::RespToAccepted(const AcceptedInformationInfo& resp) {
  if (impl_) {
    impl_->RespToAccepted(resp);
  }
}

void DuiWindowFinder::OnFoundWindowAccepted() {
  if (impl_) {
    impl_->Close();
  }
}
void DuiWindowFinder::OnWindowFinding() {}
void DuiWindowFinder::OnWindowFound() {}

END_NAMESPACE_X_PLAT_LIB_NAME_WIN_UIKIT
