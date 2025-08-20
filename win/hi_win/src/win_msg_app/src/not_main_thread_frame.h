#pragma once

#include "uikit/dui_window.h"

#define UI_WNDSTYLE_DIALOG                                                                                  \
  (WS_VISIBLE | WS_POPUPWINDOW | WS_CAPTION | WS_DLGFRAME | WS_CLIPSIBLINGS | WS_CLIPCHILDREN | DS_CENTER | \
   DS_MODALFRAME)

class NotMainThreadFrame : public WIN_UIKIT::DuiWindow {
 public:
  void Exec() {
    Create(nullptr, L"NotMainThreadFrame", UI_WNDSTYLE_DIALOG, WS_EX_DLGMODALFRAME, 0, 0, 800, 600);
    CenterWindow();
    ShowNormal();
  }

 protected:
  LPCTSTR GetWindowClassName() const override;

  LRESULT HandleMessage(UINT msg, WPARAM wparam, LPARAM lparam) override;

 private:
  HWND edit_{nullptr};
};
