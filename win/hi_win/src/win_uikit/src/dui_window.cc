#include "uikit/dui_window.h"

// win api
#include <windowsx.h>

BEGIN_NAMESPACE_WIN_UIKIT

DuiWindow::DuiWindow() : old_wnd_proc_(::DefWindowProc) {}
DuiWindow::~DuiWindow() {}

bool DuiWindow::RegisterWindowClass() {
  WNDCLASS wnd_cls = {0};
  wnd_cls.style = GetClassStyle();
  wnd_cls.cbClsExtra = 0;
  wnd_cls.cbWndExtra = 0;
  wnd_cls.hIcon = nullptr;
  wnd_cls.lpfnWndProc = &DuiWindow::WindowProc;
  wnd_cls.hInstance = ::GetModuleHandle(nullptr);
  wnd_cls.hCursor = ::LoadCursor(nullptr, IDC_ARROW);
  wnd_cls.hbrBackground = (HBRUSH)(COLOR_WINDOW + 1);
  wnd_cls.lpszMenuName = nullptr;
  wnd_cls.lpszClassName = GetWindowClassName();
  ATOM ret = ::RegisterClassW(&wnd_cls);
  DWORD err_code = ::GetLastError();
  return (ret != 0 || err_code == ERROR_CLASS_ALREADY_EXISTS);
}
bool DuiWindow::RegisterSuperClass() {
  WNDCLASSEX wc = {0};
  wc.cbSize = sizeof(WNDCLASSEX);
  if (!::GetClassInfoEx(NULL, GetSuperClassName(), &wc)) {
    if (!::GetClassInfoEx(::GetModuleHandle(nullptr), GetSuperClassName(), &wc)) {
      return false;
    }
  }
  old_wnd_proc_ = wc.lpfnWndProc;
  wc.lpfnWndProc = &DuiWindow::ControlProc;
  wc.hInstance = ::GetModuleHandle(nullptr);
  wc.lpszClassName = GetWindowClassName();
  ATOM ret = ::RegisterClassExW(&wc);
  return (ret != 0 || ::GetLastError() == ERROR_CLASS_ALREADY_EXISTS);
}

HWND DuiWindow::Create(HWND parent_hwnd, LPCTSTR window_name, DWORD style, DWORD ex_style, int x, int y, int cx, int cy,
                       HMENU hmenu) {
  if (GetSuperClassName() != nullptr && !RegisterSuperClass()) {
    return nullptr;
  }
  if (GetSuperClassName() == nullptr && !RegisterWindowClass()) {
    return nullptr;
  }
  hwnd_ = ::CreateWindowExW(ex_style, GetWindowClassName(), window_name, style, x, y, cx, cy, parent_hwnd, hmenu,
                            ::GetModuleHandleW(nullptr), this);
  if (hwnd_ == nullptr) {
    DWORD err_code = GetLastError();
    if (err_code == 0) {
      err_code = 0;
    }
    // LOG_WARN() << "CreateWindowExW failed: " << GetLastError();
  }
  return hwnd_;
}
HWND DuiWindow::Subclass(HWND hwnd) {
  old_wnd_proc_ = SubclassWindow(hwnd, &DuiWindow::WindowProc);
  if (old_wnd_proc_ == nullptr) {
    return nullptr;
  }
  subclassed_ = true;
  hwnd_ = hwnd;
  return hwnd_;
}
void DuiWindow::Unsubclass() {
  if (!::IsWindow(hwnd_)) {
    return;
  }
  if (!subclassed_) {
    return;
  }
  SubclassWindow(hwnd_, old_wnd_proc_);
  old_wnd_proc_ = ::DefWindowProc;
  subclassed_ = false;
}
bool DuiWindow::ShowModal() {
  HWND parent_hwnd = GetWindowOwner(hwnd_);
  ::ShowWindow(hwnd_, SW_SHOWNORMAL);
  ::EnableWindow(parent_hwnd, FALSE);
  MSG msg = {0};
  while (::IsWindow(hwnd_) && ::GetMessageW(&msg, nullptr, 0, 0)) {
    if (msg.message == WM_CLOSE) {
      ::EnableWindow(parent_hwnd, TRUE);
      ::SetFocus(parent_hwnd);
    }
    {
      ::TranslateMessage(&msg);
      ::DispatchMessage(&msg);
    }
    if (msg.message == WM_QUIT) {
      break;
    }
  }
  ::EnableWindow(parent_hwnd, TRUE);
  ::SetFocus(parent_hwnd);
  if (msg.message == WM_QUIT) {
    ::PostQuitMessage(static_cast<int>(msg.wParam));
  }
  return true;
}
void DuiWindow::ShowNormal() { ::ShowWindow(hwnd_, SW_SHOWNORMAL); }
void DuiWindow::Close() {
  if (!::IsWindow(hwnd_)) {
    return;
  }
  ::PostMessage(hwnd_, WM_CLOSE, 0, 0);
}
void DuiWindow::CenterWindow() {
  RECT dlg_area = {0};
  ::GetWindowRect(hwnd_, &dlg_area);
  RECT work_area = {0};
  RECT center_area = {0};
  HWND center_hwnd = ::GetWindowOwner(hwnd_);
  ::SystemParametersInfo(SPI_GETWORKAREA, 0, &work_area, 0);
  if (center_hwnd == nullptr) {
    center_area = work_area;
  } else {
    ::GetWindowRect(center_hwnd, &center_area);
  }

  int dlg_width = dlg_area.right - dlg_area.left;
  int dlg_height = dlg_area.bottom - dlg_area.top;
  int center_width = center_area.right - center_area.left;
  int center_heigth = center_area.bottom - center_area.top;

  // Find dialog's upper left based on rcCenter
  int x_left = (center_area.left + center_area.right) / 2 - dlg_width / 2;
  int y_top = (center_area.top + center_area.bottom) / 2 - dlg_height / 2;

  // The dialog is outside the screen, move it inside
  if (center_width < dlg_width) {
    if (x_left < work_area.left)
      x_left = work_area.left;
    else if (x_left + dlg_width > work_area.right)
      x_left = work_area.right - dlg_width;
  }
  if (center_heigth < dlg_height) {
    if (y_top < work_area.top)
      y_top = work_area.top;
    else if (y_top + dlg_height > work_area.bottom)
      y_top = work_area.bottom - dlg_height;
  }
  ::SetWindowPos(hwnd_, NULL, x_left, y_top, -1, -1, SWP_NOSIZE | SWP_NOZORDER | SWP_NOACTIVATE);
}

LPCTSTR DuiWindow::GetSuperClassName() const { return nullptr; }
UINT DuiWindow::GetClassStyle() const { return CS_VREDRAW | CS_HREDRAW | CS_DBLCLKS | CS_SAVEBITS; }

LRESULT DuiWindow::HandleMessage(UINT msg, WPARAM wparam, LPARAM lparam) {
  return ::CallWindowProc(old_wnd_proc_, hwnd_, msg, wparam, lparam);
}

LRESULT CALLBACK DuiWindow::WindowProc(HWND hwnd, UINT msg, WPARAM wparam, LPARAM lparam) {
  DuiWindow* the_wnd = nullptr;
  if (msg == WM_NCCREATE) {
    LPCREATESTRUCT lpcs = reinterpret_cast<LPCREATESTRUCT>(lparam);
    the_wnd = static_cast<DuiWindow*>(lpcs->lpCreateParams);
    the_wnd->hwnd_ = hwnd;
    ::SetWindowLongPtrW(hwnd, GWLP_USERDATA, reinterpret_cast<LPARAM>(the_wnd));
  } else {
    the_wnd = reinterpret_cast<DuiWindow*>(::GetWindowLongPtrW(hwnd, GWLP_USERDATA));
    if (msg == WM_NCDESTROY && the_wnd != nullptr) {
      LRESULT lres = ::CallWindowProcW(the_wnd->old_wnd_proc_, hwnd, msg, wparam, lparam);
      ::SetWindowLongPtrW(the_wnd->hwnd_, GWLP_USERDATA, 0);
      if (the_wnd->subclassed_) {
        the_wnd->Unsubclass();
      }
      the_wnd->hwnd_ = nullptr;
      return lres;
    }
  }
  if (the_wnd != nullptr) {
    return the_wnd->HandleMessage(msg, wparam, lparam);
  } else {
    return ::DefWindowProc(hwnd, msg, wparam, lparam);
  }
}
LRESULT CALLBACK DuiWindow::ControlProc(HWND hwnd, UINT msg, WPARAM wparam, LPARAM lparam) {
  DuiWindow* the_wnd = nullptr;
  if (msg == WM_NCCREATE) {
    LPCREATESTRUCT lpcs = reinterpret_cast<LPCREATESTRUCT>(lparam);
    the_wnd = static_cast<DuiWindow*>(lpcs->lpCreateParams);
    ::SetPropW(hwnd, L"WndX", (HANDLE)the_wnd);
    the_wnd->hwnd_ = hwnd;
  } else {
    the_wnd = reinterpret_cast<DuiWindow*>(::GetPropW(hwnd, L"WndX"));
    if (msg == WM_NCDESTROY && the_wnd != nullptr) {
      LRESULT lres = ::CallWindowProcW(the_wnd->old_wnd_proc_, hwnd, msg, wparam, lparam);
      if (the_wnd->subclassed_) {
        the_wnd->Unsubclass();
      }
      ::SetPropW(hwnd, L"WndX", 0);
      the_wnd->hwnd_ = nullptr;
      return lres;
    }
  }
  if (the_wnd != nullptr) {
    return the_wnd->HandleMessage(msg, wparam, lparam);
  } else {
    return ::DefWindowProc(hwnd, msg, wparam, lparam);
  }
}

END_NAMESPACE_WIN_UIKIT
