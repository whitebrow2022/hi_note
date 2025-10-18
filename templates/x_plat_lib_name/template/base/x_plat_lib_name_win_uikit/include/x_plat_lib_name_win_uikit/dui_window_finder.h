#pragma once

#include <string>

#include "x_plat_lib_name_win_uikit/x_plat_lib_name_win_uikit_export.h"

BEGIN_NAMESPACE_X_PLAT_LIB_NAME_WIN_UIKIT

class X_PLAT_LIB_NAME_WIN_UIKIT_API DuiWindowFinder {
 public:
  struct ReqInfo {
    void* main_window_hwnd{nullptr};
    std::wstring description;
    std::wstring accept_button_text;
    std::wstring reject_button_text;
  };
  struct RespInfo {
    void* found_window_hwnd{nullptr};
  };

  struct AcceptedInformationInfo {
    bool success;
    std::wstring title;
    std::wstring content;
  };

 public:
  enum DialogCode {
    kUnknown,
    kAccepted,
    kRejected,
  };

 public:
  DuiWindowFinder();
  virtual ~DuiWindowFinder();

 public:
  void SetReqInfo(const ReqInfo& req);
  int Exec();
  RespInfo GetRespInfo();
  void SetMoreStatusInfo(const std::wstring& more_status_info);
  void RespToAccepted(const AcceptedInformationInfo& resp);

 protected:
  virtual void OnFoundWindowAccepted();
  virtual void OnWindowFinding();
  virtual void OnWindowFound();

 private:
  class Impl;

 private:
  Impl* impl_{nullptr};
};

END_NAMESPACE_X_PLAT_LIB_NAME_WIN_UIKIT
