#include "dui_window_finder_impl.h"

//
#include <windowsx.h>

//
#include "x_plat_lib_name_base/log/logger.h"

//
#include "image_util.h"

//
#include "findere_bmp.h"
#include "finderf_bmp.h"
#include "searchw_cur.h"

#define BULLSEYE_CENTER_X_OFFSET 15
#define BULLSEYE_CENTER_Y_OFFSET 18

#define UI_WNDSTYLE_DIALOG                                                                                  \
  (WS_VISIBLE | WS_POPUPWINDOW | WS_CAPTION | WS_DLGFRAME | WS_CLIPSIBLINGS | WS_CLIPCHILDREN | DS_CENTER | \
   DS_MODALFRAME)
#define UI_CLASSSTYLE_DIALOG (CS_VREDRAW | CS_HREDRAW | CS_DBLCLKS | CS_SAVEBITS)

#define IDC_BUTTON_OK 1001
#define IDC_BUTTON_CANCEL 1002
#define IDC_STATIC_INFO 1003
#define IDC_STATIC_FIND_TOOL 1004
#define IDC_STATIC_ICON_FINDER_TOOL 1005
#define IDC_STATIC_X_POS_KEY 1006
#define IDC_STATIC_X_POS_VALUE 1007
#define IDC_EDIT_STATUS 1008

#define WM_DUI_FINDER_ACCEPTED_INFORMATION WM_USER + 1

BEGIN_NAMESPACE_X_PLAT_LIB_NAME_WIN_UIKIT

DuiWindowFinder::Impl::Impl(DuiWindowFinder* owner) : owner_(owner), old_wnd_proc_(::DefWindowProc) {
  font_ = CreateFontW(font_size_, 0, 0, 0, FW_NORMAL, FALSE, FALSE, FALSE, DEFAULT_CHARSET, OUT_DEFAULT_PRECIS,
                      CLIP_DEFAULT_PRECIS, DEFAULT_QUALITY, DEFAULT_PITCH | FF_SWISS, L"Microsoft YaHei");

  finder_tool_filled_hbitmap_ = CreateHBitmapFromBmpContent(reinterpret_cast<char*>(res_finderf_bmp), finderf_bmp_len);
  finder_tool_empty_hbitmap_ = CreateHBitmapFromBmpContent(reinterpret_cast<char*>(res_findere_bmp), findere_bmp_len);
  search_window_cursor_ = CreateHCursorFromCurContent(reinterpret_cast<char*>(res_searchw_cur), searchw_cur_len);
  rectangle_pen_ = CreatePen(PS_SOLID, 3, RGB(255, 0, 0));
  accept_button_text_ = L"Ok";
  reject_button_text_ = L"Cancel";
  description_ =
      L"Search for a window by pressing the left-mouse button on the Finder Tool and then dragging it over "
      L"a window and then releasing the mouse button to select the window.";
}
DuiWindowFinder::Impl::~Impl() {
  ::DeleteObject(font_);
  ::DeleteObject(finder_tool_filled_hbitmap_);
  ::DeleteObject(finder_tool_empty_hbitmap_);
  ::DeleteObject(search_window_cursor_);
  ::DeleteObject(rectangle_pen_);
}
void DuiWindowFinder::Impl::SetReqInfo(const DuiWindowFinder::ReqInfo& req) {
  main_window_hwnd_ = reinterpret_cast<HWND>(req.main_window_hwnd);
  if (!req.description.empty()) {
    description_ = req.description;
    if (decription_hwnd_) {
      SendMessage(decription_hwnd_, WM_SETTEXT, 0, (LPARAM)req.description.c_str());
    }
  }
  if (!req.accept_button_text.empty()) {
    accept_button_text_ = req.accept_button_text;
    if (accept_button_hwnd_) {
      SendMessage(accept_button_hwnd_, WM_SETTEXT, 0, (LPARAM)req.accept_button_text.c_str());
    }
  }
  if (req.reject_button_text.empty()) {
    reject_button_text_ = L"";
    ShowWindow(reject_button_hwnd_, SW_HIDE);
  } else {
    reject_button_text_ = req.reject_button_text;
    ShowWindow(reject_button_hwnd_, SW_NORMAL);
    SendMessage(reject_button_hwnd_, WM_SETTEXT, 0, (LPARAM)req.reject_button_text.c_str());
  }
}
DuiWindowFinder::DialogCode DuiWindowFinder::Impl::Exec() {
  more_status_info_.clear();
  Create(main_window_hwnd_, L"DuiWindowFinder", UI_WNDSTYLE_DIALOG, WS_EX_DLGMODALFRAME, 0, 0, 400, 480);
  CenterWindow();
  ShowModal();
  return dialog_code_;
}
DuiWindowFinder::RespInfo DuiWindowFinder::Impl::GetRespInfo() {
  DuiWindowFinder::RespInfo resp_info;
  resp_info.found_window_hwnd = found_window_hwnd_;
  return resp_info;
}
void DuiWindowFinder::Impl::SetMoreStatusInfo(const std::wstring& more_status_info) {
  more_status_info_ = more_status_info;
}
void DuiWindowFinder::Impl::RespToAccepted(const DuiWindowFinder::AcceptedInformationInfo& resp) {
  accepted_information_ = resp;
  PostMessage(hwnd_, WM_DUI_FINDER_ACCEPTED_INFORMATION, 0, 0);
}

bool DuiWindowFinder::Impl::RegisterWindowClass() {
  WNDCLASS wnd_cls = {0};
  wnd_cls.style = GetClassStyle();
  wnd_cls.cbClsExtra = 0;
  wnd_cls.cbWndExtra = 0;
  wnd_cls.hIcon = nullptr;
  wnd_cls.lpfnWndProc = &DuiWindowFinder::Impl::WindowProc;
  wnd_cls.hInstance = ::GetModuleHandle(nullptr);
  wnd_cls.hCursor = ::LoadCursor(nullptr, IDC_ARROW);
  wnd_cls.hbrBackground = (HBRUSH)(COLOR_WINDOW + 1);
  wnd_cls.lpszMenuName = nullptr;
  wnd_cls.lpszClassName = GetWindowClassName();
  ATOM ret = ::RegisterClassW(&wnd_cls);
  return (ret != 0 || ::GetLastError() == ERROR_CLASS_ALREADY_EXISTS);
}
bool DuiWindowFinder::Impl::RegisterSuperClass() {
  WNDCLASSEX wc = {0};
  wc.cbSize = sizeof(WNDCLASSEX);
  if (!::GetClassInfoEx(NULL, GetSuperClassName(), &wc)) {
    if (!::GetClassInfoEx(::GetModuleHandle(nullptr), GetSuperClassName(), &wc)) {
      return false;
    }
  }
  old_wnd_proc_ = wc.lpfnWndProc;
  wc.lpfnWndProc = &DuiWindowFinder::Impl::ControlProc;
  wc.hInstance = ::GetModuleHandle(nullptr);
  wc.lpszClassName = GetWindowClassName();
  ATOM ret = ::RegisterClassExW(&wc);
  return (ret != 0 || ::GetLastError() == ERROR_CLASS_ALREADY_EXISTS);
}

HWND DuiWindowFinder::Impl::Create(HWND parent_hwnd, LPCTSTR window_name, DWORD style, DWORD ex_style, int x, int y,
                                   int cx, int cy, HMENU hmenu) {
  if (GetSuperClassName() != nullptr && !RegisterSuperClass()) {
    return nullptr;
  }
  if (GetSuperClassName() == nullptr && !RegisterWindowClass()) {
    return nullptr;
  }
  hwnd_ = ::CreateWindowExW(ex_style, GetWindowClassName(), window_name, style, x, y, cx, cy, parent_hwnd, hmenu,
                            ::GetModuleHandleW(nullptr), this);
  if (hwnd_ == nullptr) {
    LOG_WARN() << "CreateWindowExW failed: " << GetLastError();
  }
  return hwnd_;
}
HWND DuiWindowFinder::Impl::Subclass(HWND hwnd) {
  old_wnd_proc_ = SubclassWindow(hwnd, &DuiWindowFinder::Impl::WindowProc);
  if (old_wnd_proc_ == nullptr) {
    return nullptr;
  }
  subclassed_ = true;
  hwnd_ = hwnd;
  return hwnd_;
}
void DuiWindowFinder::Impl::Unsubclass() {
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
bool DuiWindowFinder::Impl::ShowModal() {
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
void DuiWindowFinder::Impl::Close() {
  if (!::IsWindow(hwnd_)) {
    return;
  }
  ::PostMessage(hwnd_, WM_CLOSE, 0, 0);
}
void DuiWindowFinder::Impl::CenterWindow() {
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

LPCTSTR DuiWindowFinder::Impl::GetWindowClassName() const {
  if (window_class_name_.empty()) {
    return nullptr;
  }
  return window_class_name_.c_str();
}
LPCTSTR DuiWindowFinder::Impl::GetSuperClassName() const {
  if (super_class_name_.empty()) {
    return nullptr;
  }
  return super_class_name_.c_str();
}
UINT DuiWindowFinder::Impl::GetClassStyle() const { return UI_CLASSSTYLE_DIALOG; }

LRESULT DuiWindowFinder::Impl::HandleMessage(UINT msg, WPARAM wparam, LPARAM lparam) {
  LRESULT lres = 0;
  if (msg == WM_CREATE) {
    Init();
    return lres;
  } else if (msg == WM_ERASEBKGND) {
    HDC hdc = (HDC)wparam;
    RECT rect;
    GetClientRect(hwnd_, &rect);
    HBRUSH brush = CreateSolidBrush(GetSysColor(COLOR_WINDOW));
    FillRect(hdc, &rect, brush);
    DeleteObject(brush);
    return 1;
  } else if (msg == WM_CTLCOLORSTATIC) {
    HWND hwnd_control = (HWND)lparam;
    if (hwnd_control == find_tool_hwnd_ || hwnd_control == find_tool_icon_hwnd_ || hwnd_control == x_pos_key_hwnd_ ||
        hwnd_control == y_pos_key_hwnd_) {
      HDC hdc = (HDC)wparam;
      SetBkMode(hdc, TRANSPARENT);
      return (LRESULT)GetStockObject(NULL_BRUSH);
    }
  } else if (msg == WM_COMMAND) {
    int id = LOWORD(wparam);
    if (id == IDC_STATIC_ICON_FINDER_TOOL) {
      // Because the IDC_STATIC_ICON_FINDER_TOOL static control is set with the SS_NOTIFY
      // flag, the Search Window's dialog box will be sent a WM_COMMAND message when this
      // static control is clicked.
      SearchWindow();
      return 0;
    } else if (id == IDC_BUTTON_OK) {
      owner_->OnFoundWindowAccepted();
      if (IsWindow(found_window_hwnd_)) {
        DisplayInfoOnFoundWindow(found_window_hwnd_);
      }
      dialog_code_ = DuiWindowFinder::kAccepted;
      return 0;
    } else if (id == IDC_BUTTON_CANCEL) {
      Close();
      return 0;
    }
  } else if (msg == WM_MOUSEMOVE) {
    if (start_search_window_) {
      POINT screenpoint;
      HWND found_window_hwnd = NULL;
      // Must use GetCursorPos() instead of calculating from "lParam".
      GetCursorPos(&screenpoint);

      // Display global positioning in the dialog box.
      std::wstring text_wstr;
      {
        std::wstringstream wss;
        wss << screenpoint.x;
        text_wstr = wss.str();
      }
      SendMessage(x_pos_value_hwnd_, WM_SETTEXT, 0, (LPARAM)text_wstr.c_str());
      {
        std::wstringstream wss;
        wss << screenpoint.y;
        text_wstr = wss.str();
      }
      SendMessage(y_pos_value_hwnd_, WM_SETTEXT, 0, (LPARAM)text_wstr.c_str());

      // wsprintf(szText, "%d", screenpoint.y);
      // SetDlgItemText(hwndDialog, IDC_STATIC_Y_POS, szText);

      // Determine the window that lies underneath the mouse cursor.
      found_window_hwnd = WindowFromPoint(screenpoint);

      // Check first for validity.
      if (CheckWindowValidity(found_window_hwnd)) {
        // We have just found a new window.

        owner_->OnWindowFinding();

        // Display some information on this found window.
        DisplayInfoOnFoundWindow(found_window_hwnd);

        // If there was a previously found window, we must instruct it to refresh itself.
        // This is done to remove any highlighting effects drawn by us.
        if (found_window_hwnd_) {
          RefreshWindow(found_window_hwnd_);
        }

        // Indicate that this found window is now the current global found window.
        found_window_hwnd_ = found_window_hwnd;

        // We now highlight the found window.
        HighlightFoundWindow(found_window_hwnd_);
      }
    }
  } else if (msg == WM_LBUTTONUP) {
    if (start_search_window_) {
      // Only when we have started the window searching operation will we
      // be interested when the user lifts up the left mouse button.
      // If we had a previous cursor, set the screen cursor to the previous one.
      // The cursor is to stay exactly where it is currently located when the
      // left mouse button is lifted.
      if (previous_cursor_) {
        SetCursor(previous_cursor_);
      }

      // If there was a found window, refresh it so that its highlighting is erased.
      if (found_window_hwnd_) {
        RefreshWindow(found_window_hwnd_);
      }

      // Set the bitmap on the Finder Tool icon to be the bitmap with the bullseye bitmap.
      SetFinderToolImage(true);

      // Very important : must release the mouse capture.
      ReleaseCapture();

      // Make the main window appear normally.
      ShowWindow(main_window_hwnd_, SW_SHOWNORMAL);

      // Set the global search window flag to FALSE.
      start_search_window_ = false;

      owner_->OnWindowFound();
      DisplayInfoOnFoundWindow(found_window_hwnd_);
      if (IsWindow(found_window_hwnd_)) {
        ::EnableWindow(accept_button_hwnd_, TRUE);
      }
    }
  } else if (msg == WM_DUI_FINDER_ACCEPTED_INFORMATION) {
    if (!accepted_information_.title.empty() && !accepted_information_.content.empty()) {
      UINT info_type = 0;
      if (accepted_information_.success) {
        info_type = MB_ICONINFORMATION;
      } else {
        info_type = MB_ICONWARNING;
      }
      MessageBoxW(hwnd_, accepted_information_.content.c_str(), accepted_information_.title.c_str(), info_type);
    }
  }

  return ::CallWindowProc(old_wnd_proc_, hwnd_, msg, wparam, lparam);
}

LRESULT CALLBACK DuiWindowFinder::Impl::WindowProc(HWND hwnd, UINT msg, WPARAM wparam, LPARAM lparam) {
  DuiWindowFinder::Impl* the_wnd = nullptr;
  if (msg == WM_NCCREATE) {
    LPCREATESTRUCT lpcs = reinterpret_cast<LPCREATESTRUCT>(lparam);
    the_wnd = static_cast<DuiWindowFinder::Impl*>(lpcs->lpCreateParams);
    the_wnd->hwnd_ = hwnd;
    ::SetWindowLongPtrW(hwnd, GWLP_USERDATA, reinterpret_cast<LPARAM>(the_wnd));
  } else {
    the_wnd = reinterpret_cast<DuiWindowFinder::Impl*>(::GetWindowLongPtrW(hwnd, GWLP_USERDATA));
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
LRESULT CALLBACK DuiWindowFinder::Impl::ControlProc(HWND hwnd, UINT msg, WPARAM wparam, LPARAM lparam) {
  DuiWindowFinder::Impl* the_wnd = nullptr;
  if (msg == WM_NCCREATE) {
    LPCREATESTRUCT lpcs = reinterpret_cast<LPCREATESTRUCT>(lparam);
    the_wnd = static_cast<DuiWindowFinder::Impl*>(lpcs->lpCreateParams);
    ::SetPropW(hwnd, L"WndX", (HANDLE)the_wnd);
    the_wnd->hwnd_ = hwnd;
  } else {
    the_wnd = reinterpret_cast<DuiWindowFinder::Impl*>(::GetPropW(hwnd, L"WndX"));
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

void DuiWindowFinder::Impl::Init() {
  RECT client_area;
  ::GetClientRect(hwnd_, &client_area);
  int client_width = client_area.right - client_area.left;
  int client_heigth = client_area.bottom - client_area.top;

  const int line_height = font_size_ + 4;

  const int card_h_space = 10;
  const int card_v_space = 10;

  const int first_card_button_width = 60;
  const int first_card_height = line_height * 4;
  const int first_card_left = 10;
  const int first_card_top = 10;
  const int first_card_width = client_width - first_card_button_width - 2 * first_card_left - card_h_space;

  const int first_card_button_left = first_card_left + first_card_width + card_h_space;
  const int first_card_button_ok_top = first_card_top + ((first_card_height - 2 * line_height - card_v_space) / 2);
  const int first_card_button_cancel_top = first_card_button_ok_top + line_height + card_v_space;
  {
    accept_button_hwnd_ =
        CreateWindowExW(0, L"BUTTON", accept_button_text_.c_str(), WS_CHILD | WS_VISIBLE | BS_DEFPUSHBUTTON,
                        first_card_button_left, first_card_button_ok_top, first_card_button_width, line_height, hwnd_,
                        (HMENU)IDC_BUTTON_OK, (HINSTANCE)GetWindowLongPtr(hwnd_, GWLP_HINSTANCE), NULL);
    SendMessage(accept_button_hwnd_, WM_SETFONT, (WPARAM)font_, TRUE);
    ::EnableWindow(accept_button_hwnd_, FALSE);
  }
  {
    DWORD wnd_style = WS_CHILD | BS_PUSHBUTTON;
    if (!reject_button_text_.empty()) {
      wnd_style |= WS_VISIBLE;
    }
    reject_button_hwnd_ =
        CreateWindowExW(0, L"BUTTON", reject_button_text_.c_str(), wnd_style, first_card_button_left,
                        first_card_button_cancel_top, first_card_button_width, line_height, hwnd_,
                        (HMENU)IDC_BUTTON_CANCEL, (HINSTANCE)GetWindowLongPtr(hwnd_, GWLP_HINSTANCE), NULL);
    SendMessage(reject_button_hwnd_, WM_SETFONT, (WPARAM)font_, TRUE);
  }
  {
    decription_hwnd_ =
        CreateWindowExW(0, L"STATIC", description_.c_str(), WS_CHILD | WS_VISIBLE | SS_SUNKEN, first_card_left,
                        first_card_top, first_card_width, first_card_height, hwnd_, (HMENU)IDC_STATIC_INFO,
                        (HINSTANCE)GetWindowLongPtr(hwnd_, GWLP_HINSTANCE), NULL);
    SendMessage(decription_hwnd_, WM_SETFONT, (WPARAM)font_, TRUE);
  }

  const int second_card_tip_width = 60;
  const int second_card_tip_heigth = line_height;
  const int second_card_icon_width = 20;
  const int second_card_icon_heigth = 20;

  const int second_card_top = first_card_top + first_card_height + card_v_space;
  const int second_card_left = first_card_left;
  int second_card_heigth =
      second_card_tip_heigth > second_card_icon_width ? second_card_tip_heigth : second_card_icon_width;

  int second_card_tip_top = second_card_top + (second_card_heigth - second_card_tip_heigth) / 2;
  int second_card_tip_left =
      second_card_left +
      (client_width - (second_card_tip_width + card_h_space + second_card_icon_width) - 2 * second_card_left) / 2 -
      second_card_tip_width;
  int second_card_icon_left = second_card_tip_left + second_card_tip_width + card_h_space;
  int second_card_icon_top = second_card_top + (second_card_heigth - second_card_icon_heigth) / 2;
  {
    HWND child_hwnd =
        CreateWindowExW(0, L"STATIC", L"Finder Tool :", WS_CHILD | WS_VISIBLE, second_card_tip_left,
                        second_card_tip_top, second_card_tip_width, second_card_tip_heigth, hwnd_,
                        (HMENU)IDC_STATIC_FIND_TOOL, (HINSTANCE)GetWindowLongPtr(hwnd_, GWLP_HINSTANCE), NULL);
    SendMessage(child_hwnd, WM_SETFONT, (WPARAM)font_, TRUE);
    find_tool_hwnd_ = child_hwnd;

    find_tool_icon_hwnd_ =
        CreateWindowExW(0, L"STATIC", L"xx", WS_CHILD | WS_VISIBLE | SS_BITMAP | SS_NOTIFY, second_card_icon_left,
                        second_card_icon_top, second_card_icon_width, second_card_icon_heigth, hwnd_,
                        (HMENU)IDC_STATIC_ICON_FINDER_TOOL, (HINSTANCE)GetWindowLongPtr(hwnd_, GWLP_HINSTANCE), NULL);
    SetFinderToolImage(true);
  }

  const int xy_pos_card_top = second_card_top + second_card_heigth + card_v_space + 2 * card_v_space;
  const int xy_pos_card_left = first_card_left;
  const int x_pos_card_heigth = line_height;
  const int y_pos_card_heigth = line_height;
  const int xy_pos_card_heigth = x_pos_card_heigth + card_v_space + y_pos_card_heigth;

  const int x_pos_card_left = xy_pos_card_left;
  const int x_pos_card_key_left = x_pos_card_left;
  const int x_pos_card_key_top = xy_pos_card_top;
  const int x_pos_card_key_width = 40;
  const int x_pos_card_key_height = x_pos_card_heigth;
  const int x_pos_card_value_left = x_pos_card_left + x_pos_card_key_width + card_h_space;
  const int x_pos_card_value_top = xy_pos_card_top;
  const int x_pos_card_value_width = 80;
  const int x_pos_card_value_height = x_pos_card_heigth;

  const int y_pos_card_left = xy_pos_card_left;
  const int y_pos_card_key_left = y_pos_card_left;
  const int y_pos_card_key_top = xy_pos_card_top + x_pos_card_heigth + card_v_space;
  const int y_pos_card_key_width = 40;
  const int y_pos_card_key_height = y_pos_card_heigth;
  const int y_pos_card_value_left = y_pos_card_left + y_pos_card_key_width + card_h_space;
  const int y_pos_card_value_top = y_pos_card_key_top;
  const int y_pos_card_value_width = 80;
  const int y_pos_card_value_height = y_pos_card_heigth;
  {
    x_pos_key_hwnd_ =
        CreateWindowExW(0, L"STATIC", L"X Pos :", WS_CHILD | WS_VISIBLE, x_pos_card_key_left, x_pos_card_key_top,
                        x_pos_card_key_width, x_pos_card_key_height, hwnd_, (HMENU)IDC_STATIC_X_POS_KEY,
                        (HINSTANCE)GetWindowLongPtr(hwnd_, GWLP_HINSTANCE), NULL);
    SendMessage(x_pos_key_hwnd_, WM_SETFONT, (WPARAM)font_, TRUE);
    x_pos_value_hwnd_ =
        CreateWindowExW(0, L"STATIC", L"", WS_CHILD | WS_VISIBLE, x_pos_card_value_left, x_pos_card_value_top,
                        x_pos_card_value_width, x_pos_card_value_height, hwnd_, (HMENU)IDC_STATIC_X_POS_VALUE,
                        (HINSTANCE)GetWindowLongPtr(hwnd_, GWLP_HINSTANCE), NULL);
    SendMessage(x_pos_value_hwnd_, WM_SETFONT, (WPARAM)font_, TRUE);

    y_pos_key_hwnd_ =
        CreateWindowExW(0, L"STATIC", L"Y Pos :", WS_CHILD | WS_VISIBLE, y_pos_card_key_left, y_pos_card_key_top,
                        y_pos_card_key_width, y_pos_card_key_height, hwnd_, (HMENU)IDC_STATIC_X_POS_KEY,
                        (HINSTANCE)GetWindowLongPtr(hwnd_, GWLP_HINSTANCE), NULL);
    SendMessage(y_pos_key_hwnd_, WM_SETFONT, (WPARAM)font_, TRUE);
    y_pos_value_hwnd_ =
        CreateWindowExW(0, L"STATIC", L"", WS_CHILD | WS_VISIBLE, y_pos_card_value_left, y_pos_card_value_top,
                        y_pos_card_value_width, y_pos_card_value_height, hwnd_, (HMENU)IDC_STATIC_X_POS_VALUE,
                        (HINSTANCE)GetWindowLongPtr(hwnd_, GWLP_HINSTANCE), NULL);
    SendMessage(y_pos_value_hwnd_, WM_SETFONT, (WPARAM)font_, TRUE);
  }

  const int status_card_left = first_card_left;
  const int status_card_top = xy_pos_card_top + xy_pos_card_heigth + card_v_space;
  const int status_card_height = client_heigth - card_v_space - status_card_top;
  const int status_card_width = client_width - 2 * card_h_space;
  {
    status_hwnd_ =
        CreateWindowExW(0, L"EDIT", L"X Pos :", WS_CHILD | WS_VISIBLE | ES_MULTILINE | ES_AUTOHSCROLL | ES_READONLY,
                        status_card_left, status_card_top, status_card_width, status_card_height, hwnd_,
                        (HMENU)IDC_EDIT_STATUS, (HINSTANCE)GetWindowLongPtr(hwnd_, GWLP_HINSTANCE), NULL);
    SendMessage(status_hwnd_, WM_SETFONT, (WPARAM)font_, TRUE);
  }
}

void DuiWindowFinder::Impl::SetFinderToolImage(bool use_filled_image) {
  HBITMAP hbitmap_to_set = nullptr;

  if (use_filled_image) {
    // Set a FILLED image.
    hbitmap_to_set = finder_tool_filled_hbitmap_;
  } else {
    // Set an EMPTY image.
    hbitmap_to_set = finder_tool_empty_hbitmap_;
  }

  SendMessage((HWND)find_tool_icon_hwnd_,
              (UINT)STM_SETIMAGE,    // message to send
              (WPARAM)IMAGE_BITMAP,  // first message parameter
              (LPARAM)hbitmap_to_set);
}
void DuiWindowFinder::Impl::SearchWindow() {
  ::EnableWindow(accept_button_hwnd_, FALSE);
  start_search_window_ = true;
  SetFinderToolImage(false);
  MoveCursorPositionToBullsEye();
  // Set the screen cursor to the BullsEye cursor.
  if (search_window_cursor_) {
    previous_cursor_ = SetCursor(search_window_cursor_);
  } else {
    previous_cursor_ = nullptr;
  }
  // Very important : capture all mouse activities from now onwards and
  // direct all mouse messages to the "Search Window" dialog box procedure.
  SetCapture(hwnd_);

  // Hide the main window.
  ShowWindow(main_window_hwnd_, SW_HIDE);
}
void DuiWindowFinder::Impl::MoveCursorPositionToBullsEye() {
  RECT rect;
  POINT screenpoint;

  if (find_tool_icon_hwnd_) {
    // Get the screen coordinates of the static control,
    // add the appropriate pixel offsets to the center of
    // the bullseye and move the mouse cursor to this exact
    // position.
    GetWindowRect(find_tool_icon_hwnd_, &rect);
    screenpoint.x = rect.left + BULLSEYE_CENTER_X_OFFSET;
    screenpoint.y = rect.top + BULLSEYE_CENTER_Y_OFFSET;
    SetCursorPos(screenpoint.x, screenpoint.y);
  }
}
bool DuiWindowFinder::Impl::CheckWindowValidity(HWND hwnd_to_check) {
  bool ret = false;
  do {
    if (hwnd_to_check == nullptr) {
      break;
    }
    if (!IsWindow(hwnd_to_check)) {
      break;
    }
    if (found_window_hwnd_ == hwnd_to_check) {
      break;
    }
    if (main_window_hwnd_ == hwnd_to_check) {
      break;
    }
    if (hwnd_ == hwnd_to_check) {
      break;
    }
    HWND temp_hwnd = GetParent(hwnd_to_check);
    if ((temp_hwnd == hwnd_) || (temp_hwnd == main_window_hwnd_)) {
      break;
    }
    ret = true;
  } while (false);

  return ret;
}
void DuiWindowFinder::Impl::RefreshWindow(HWND hwnd_to_be_refreshed) {
  InvalidateRect(hwnd_to_be_refreshed, NULL, TRUE);
  UpdateWindow(hwnd_to_be_refreshed);
  RedrawWindow(hwnd_to_be_refreshed, NULL, NULL, RDW_FRAME | RDW_INVALIDATE | RDW_UPDATENOW | RDW_ALLCHILDREN);
}
void DuiWindowFinder::Impl::HighlightFoundWindow(HWND found_window) {
  HDC hWindowDC = NULL;       // The DC of the found window.
  HGDIOBJ hPrevPen = NULL;    // Handle of the existing pen in the DC of the found window.
  HGDIOBJ hPrevBrush = NULL;  // Handle of the existing brush in the DC of the found window.
  RECT rect;                  // Rectangle area of the found window.

  // Get the screen coordinates of the rectangle of the found window.
  GetWindowRect(found_window, &rect);

  // Get the window DC of the found window.
  hWindowDC = GetWindowDC(found_window);

  if (hWindowDC) {
    // Select our created pen into the DC and backup the previous pen.
    hPrevPen = SelectObject(hWindowDC, rectangle_pen_);

    // Select a transparent brush into the DC and backup the previous brush.
    hPrevBrush = SelectObject(hWindowDC, GetStockObject(HOLLOW_BRUSH));

    // Draw a rectangle in the DC covering the entire window area of the found window.
    Rectangle(hWindowDC, 0, 0, rect.right - rect.left, rect.bottom - rect.top);

    // Reinsert the previous pen and brush into the found window's DC.
    SelectObject(hWindowDC, hPrevPen);

    SelectObject(hWindowDC, hPrevBrush);

    // Finally release the DC.
    ReleaseDC(found_window, hWindowDC);
  }
}
void DuiWindowFinder::Impl::DisplayInfoOnFoundWindow(HWND found_window) {
  RECT found_window_area;  // Rectangle area of the found window.
  // Get the screen coordinates of the rectangle of the found window.
  GetWindowRect(found_window, &found_window_area);
  wchar_t class_name[256] = {0};
  GetClassNameW(found_window, class_name, sizeof(class_name) / sizeof(wchar_t) - 1);
  wchar_t status_text[2048] = {0};
  wsprintfW(status_text,
            L"Window Handle == 0x%08X.\r\nClass Name : %s.\r\nRECT.left == %d.\r\nRECT.top == %d.\r\nRECT.right == "
            L"%d.\r\nRECT.bottom == %d.\r\n",
            found_window, class_name, found_window_area.left, found_window_area.top, found_window_area.right,
            found_window_area.bottom);

  if (!more_status_info_.empty()) {
    std::wstringstream wss;
    wss << status_text;
    wss << L"\r\n";
    wss << more_status_info_;
    SendMessage(status_hwnd_, WM_SETTEXT, 0, (LPARAM)wss.str().c_str());
  } else {
    SendMessage(status_hwnd_, WM_SETTEXT, 0, (LPARAM)status_text);
  }
}

END_NAMESPACE_X_PLAT_LIB_NAME_WIN_UIKIT
