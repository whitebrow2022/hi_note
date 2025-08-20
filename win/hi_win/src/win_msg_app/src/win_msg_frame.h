#pragma once

#include "uikit/dui_window.h"

#define UI_WNDSTYLE_DIALOG                                                                                  \
  (WS_VISIBLE | WS_POPUPWINDOW | WS_CAPTION | WS_DLGFRAME | WS_CLIPSIBLINGS | WS_CLIPCHILDREN | DS_CENTER | \
   DS_MODALFRAME)

class WinMsgFrame : public WIN_UIKIT::DuiWindow {
 public:
  void Exec() {
    Create(nullptr, L"WinMsgFrame", UI_WNDSTYLE_DIALOG, WS_EX_DLGMODALFRAME, 0, 0, 800, 600);
    CenterWindow();
    ShowNormal();
  }

 protected:
  LPCTSTR GetWindowClassName() const override;

  LRESULT HandleMessage(UINT msg, WPARAM wparam, LPARAM lparam) override;

 private:
  HWND send_btn_{nullptr};
  HWND post_btn_{nullptr};

  HWND asyc_send_btn_{nullptr};
  HWND asyc_post_btn_{nullptr};

  HWND pop_hwnd_{nullptr};
};
