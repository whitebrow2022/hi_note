#include "not_main_thread_frame.h"

//
#include "win_msg_util.h"

LPCTSTR NotMainThreadFrame::GetWindowClassName() const { return L"NotMainThreadFrame"; }

LRESULT NotMainThreadFrame::HandleMessage(UINT msg, WPARAM wparam, LPARAM lparam) {
  // TODO:
  switch (msg) {
    case WM_CREATE: {
      edit_ = CreateWindowEx(0, L"EDIT", L"",
                             WS_CHILD | WS_VISIBLE | WS_BORDER | ES_MULTILINE | ES_AUTOVSCROLL | ES_AUTOHSCROLL,
                             CW_USEDEFAULT, CW_USEDEFAULT, CW_USEDEFAULT, CW_USEDEFAULT, GetHwnd(), nullptr,
                             (HINSTANCE)GetWindowLongPtr(GetHwnd(), GWLP_HINSTANCE), 0);
      break;
    }
    case WIN_MSG_TEST_SEND_MSG: {
      OutputDebugStringA("SendMessage to process\n");
      ::Sleep(10 * 1000);
      OutputDebugStringA("SendMessage processed\n");
      break;
    }
    case WIN_MSG_TEST_POST_MSG: {
      OutputDebugStringA("PostMessage to process\n");
      ::Sleep(10 * 1000);
      OutputDebugStringA("PostMessage processed\n");
      break;
    }
    case WM_SIZE: {
      int width = LOWORD(lparam);
      int height = HIWORD(lparam);
      MoveWindow(edit_, 10, 10, width - 20, height - 20, TRUE);
      break;
    }
    case WM_CLOSE: {
      PostQuitMessage(0);
      break;
    }
  }
  return DuiWindow::HandleMessage(msg, wparam, lparam);
}
