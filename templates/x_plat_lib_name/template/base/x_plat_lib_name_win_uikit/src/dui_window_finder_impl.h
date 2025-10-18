#pragma once

#include "x_plat_lib_name_win_uikit/dui_window_finder.h"

//
#include <Windows.h>

//
#include <string>

BEGIN_NAMESPACE_X_PLAT_LIB_NAME_WIN_UIKIT

class DuiWindowFinder::Impl {
 public:
  explicit Impl(DuiWindowFinder* owner);
  ~Impl();

 public:
  void SetReqInfo(const DuiWindowFinder::ReqInfo& req);
  DuiWindowFinder::DialogCode Exec();
  DuiWindowFinder::RespInfo GetRespInfo();
  void SetMoreStatusInfo(const std::wstring& more_status_info);
  void RespToAccepted(const DuiWindowFinder::AcceptedInformationInfo& resp);

 public:
  bool RegisterWindowClass();
  bool RegisterSuperClass();

  HWND Create(HWND parent_hwnd, LPCTSTR window_name, DWORD style, DWORD ex_style, int x = CW_USEDEFAULT,
              int y = CW_USEDEFAULT, int cx = CW_USEDEFAULT, int cy = CW_USEDEFAULT, HMENU hmenu = nullptr);
  HWND Subclass(HWND hwnd);
  void Unsubclass();
  bool ShowModal();
  void Close();
  void CenterWindow();

 private:
  LPCTSTR GetWindowClassName() const;
  LPCTSTR GetSuperClassName() const;
  UINT GetClassStyle() const;

  LRESULT HandleMessage(UINT msg, WPARAM wparam, LPARAM lparam);

  static LRESULT CALLBACK WindowProc(HWND hwnd, UINT msg, WPARAM wparam, LPARAM lparam);
  static LRESULT CALLBACK ControlProc(HWND hwnd, UINT msg, WPARAM wparam, LPARAM lparam);

 private:
  void Init();
  void SetFinderToolImage(bool use_filled_image);
  void SearchWindow();
  void MoveCursorPositionToBullsEye();
  bool CheckWindowValidity(HWND hwnd_to_check);
  void RefreshWindow(HWND hwnd_to_be_refreshed);
  void HighlightFoundWindow(HWND found_window);
  void DisplayInfoOnFoundWindow(HWND found_window);

 private:
  DuiWindowFinder* owner_{nullptr};

 private:
  HWND hwnd_{nullptr};
  WNDPROC old_wnd_proc_{nullptr};
  bool subclassed_{false};

 private:
  std::wstring window_class_name_{L"DuiWindowFinder"};
  std::wstring super_class_name_;

 private:
  HFONT font_{nullptr};
  int font_size_{16};
  HWND accept_button_hwnd_{nullptr};
  HWND reject_button_hwnd_{nullptr};
  HWND decription_hwnd_{nullptr};
  HWND find_tool_hwnd_{nullptr};
  HWND find_tool_icon_hwnd_{nullptr};
  HWND x_pos_key_hwnd_{nullptr};
  HWND x_pos_value_hwnd_{nullptr};
  HWND y_pos_key_hwnd_{nullptr};
  HWND y_pos_value_hwnd_{nullptr};
  HWND status_hwnd_{nullptr};

  HBITMAP finder_tool_filled_hbitmap_{nullptr};
  HBITMAP finder_tool_empty_hbitmap_{nullptr};
  bool start_search_window_{false};
  HCURSOR search_window_cursor_{nullptr};
  HCURSOR previous_cursor_{nullptr};
  HPEN rectangle_pen_{nullptr};

 private:
  DuiWindowFinder::DialogCode dialog_code_{DuiWindowFinder::DialogCode::kUnknown};
  HWND main_window_hwnd_{nullptr};
  std::wstring description_;
  std::wstring accept_button_text_;
  std::wstring reject_button_text_;
  HWND found_window_hwnd_{nullptr};
  std::wstring more_status_info_;
  DuiWindowFinder::AcceptedInformationInfo accepted_information_;
};

END_NAMESPACE_X_PLAT_LIB_NAME_WIN_UIKIT
