#pragma once

#include "uikit/uikit_export.h"

// win api
#include <Windows.h>

BEGIN_NAMESPACE_WIN_UIKIT

class WIN_UIKIT_API DuiWindow {
 public:
  DuiWindow();
  virtual ~DuiWindow();

 public:
  bool RegisterWindowClass();
  bool RegisterSuperClass();

  HWND Create(HWND parent_hwnd, LPCTSTR window_name, DWORD style, DWORD ex_style, int x = CW_USEDEFAULT,
              int y = CW_USEDEFAULT, int cx = CW_USEDEFAULT, int cy = CW_USEDEFAULT, HMENU hmenu = nullptr);
  HWND Subclass(HWND hwnd);
  void Unsubclass();
  bool ShowModal();
  void ShowNormal();
  void Close();
  void CenterWindow();

  HWND GetHwnd() const { return hwnd_; }

 protected:
  virtual LPCTSTR GetWindowClassName() const = 0;
  virtual LPCTSTR GetSuperClassName() const;
  virtual UINT GetClassStyle() const;

  virtual LRESULT HandleMessage(UINT msg, WPARAM wparam, LPARAM lparam);

 private:
  static LRESULT CALLBACK WindowProc(HWND hwnd, UINT msg, WPARAM wparam, LPARAM lparam);
  static LRESULT CALLBACK ControlProc(HWND hwnd, UINT msg, WPARAM wparam, LPARAM lparam);

 private:
  HWND hwnd_{nullptr};
  WNDPROC old_wnd_proc_{nullptr};
  bool subclassed_{false};
};

END_NAMESPACE_WIN_UIKIT
