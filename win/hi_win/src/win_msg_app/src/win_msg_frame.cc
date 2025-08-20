#include "win_msg_frame.h"

//
#include "win_msg_util.h"

//
#include "pop_frame.h"

#define ID_BTN_SEND 101
#define ID_BTN_POST 102
#define ID_BTN_ASYNC_SEND 103
#define ID_BTN_ASYNC_POST 104

PopFrame *pop_frame = nullptr;

constexpr char kPopFrameName[] = "pop";
constexpr char kThreadFrameName[] = "thread";

VOID SendMessageAsyncCallback(HWND /*hwnd*/, UINT /*msg*/, ULONG_PTR data_ptr, LRESULT /*lres*/) {
  const char *frame_name = reinterpret_cast<char *>(data_ptr);
  if (strcmp(frame_name, kPopFrameName) == 0) {
    OutputDebugStringA("SendMessageCallback result from pop\n");
  } else {
    OutputDebugStringA("SendMessageCallback result from thread\n");
  }
}

LPCTSTR WinMsgFrame::GetWindowClassName() const { return L"WinMsgFrame"; }

LRESULT WinMsgFrame::HandleMessage(UINT msg, WPARAM wparam, LPARAM lparam) {
  // TODO:
  switch (msg) {
    case WM_CREATE: {
      send_btn_ = CreateWindowEx(0, L"BUTTON", L"TestSendMsg", WS_CHILD | WS_VISIBLE | WS_TABSTOP | BS_DEFPUSHBUTTON,
                                 CW_USEDEFAULT, CW_USEDEFAULT, CW_USEDEFAULT, CW_USEDEFAULT, GetHwnd(),
                                 (HMENU)ID_BTN_SEND, (HINSTANCE)GetWindowLongPtr(GetHwnd(), GWLP_HINSTANCE), 0);
      post_btn_ = CreateWindowEx(0, L"BUTTON", L"TestPostMsg", WS_CHILD | WS_VISIBLE | WS_TABSTOP | BS_DEFPUSHBUTTON,
                                 CW_USEDEFAULT, CW_USEDEFAULT, CW_USEDEFAULT, CW_USEDEFAULT, GetHwnd(),
                                 (HMENU)ID_BTN_POST, (HINSTANCE)GetWindowLongPtr(GetHwnd(), GWLP_HINSTANCE), 0);
      asyc_send_btn_ = CreateWindowEx(0, L"BUTTON", L"TestSendMsgToOtherThread",
                                      WS_CHILD | WS_VISIBLE | WS_TABSTOP | BS_DEFPUSHBUTTON, CW_USEDEFAULT,
                                      CW_USEDEFAULT, CW_USEDEFAULT, CW_USEDEFAULT, GetHwnd(), (HMENU)ID_BTN_ASYNC_SEND,
                                      (HINSTANCE)GetWindowLongPtr(GetHwnd(), GWLP_HINSTANCE), 0);
      asyc_post_btn_ = CreateWindowEx(0, L"BUTTON", L"TestPostMsgToOtherThread",
                                      WS_CHILD | WS_VISIBLE | WS_TABSTOP | BS_DEFPUSHBUTTON, CW_USEDEFAULT,
                                      CW_USEDEFAULT, CW_USEDEFAULT, CW_USEDEFAULT, GetHwnd(), (HMENU)ID_BTN_ASYNC_POST,
                                      (HINSTANCE)GetWindowLongPtr(GetHwnd(), GWLP_HINSTANCE), 0);

#if USE_MSG_THREAD
      pop_frame = new PopFrame();
      pop_frame->Exec();
      pop_hwnd_ = pop_frame->GetHwnd();
#endif
      break;
    }
    case WM_SIZE: {
      int width = LOWORD(lparam);
      // int height = HIWORD(lparam);
      int sub_controls_area_width = width - 20;
      // int sub_controls_area_height = height - 20;
      int sub_controls_area_left = 10;
      int sub_controls_area_top = 10;
      int expected_btn_width = 200;
      int btn_width = (sub_controls_area_width) > expected_btn_width ? expected_btn_width : sub_controls_area_width;
      int btn_height = 30;
      int btn_space = 10;
      int send_btn_top = sub_controls_area_top;
      MoveWindow(send_btn_, sub_controls_area_left, send_btn_top, btn_width, btn_height, TRUE);
      int post_btn_top = send_btn_top + btn_height + btn_space;
      MoveWindow(post_btn_, sub_controls_area_left, post_btn_top, btn_width, btn_height, TRUE);
      int async_send_btn_top = post_btn_top + btn_height + btn_space;
      MoveWindow(asyc_send_btn_, sub_controls_area_left, async_send_btn_top, btn_width, btn_height, TRUE);
      int async_post_btn_top = async_send_btn_top + btn_height + btn_space;
      MoveWindow(asyc_post_btn_, sub_controls_area_left, async_post_btn_top, btn_width, btn_height, TRUE);
      break;
    }
    case WM_COMMAND: {
      if (LOWORD(wparam) == ID_BTN_SEND) {
#if USE_MSG_THREAD
        OutputDebugStringA("SendMessage to begin\n");
        //::SendMessage(GetThreadWndHandel(), WIN_MSG_TEST_SEND_MSG, 0, 0);
        //::SendNotifyMessage(pop_hwnd_, WIN_MSG_TEST_SEND_MSG, 0, 0);
        SendMessageCallback(pop_hwnd_, WIN_MSG_TEST_SEND_MSG, 0, 0, SendMessageAsyncCallback,
                            reinterpret_cast<ULONG_PTR>(kPopFrameName));
        OutputDebugStringA("SendMessage finished\n");
#endif
      } else if (LOWORD(wparam) == ID_BTN_POST) {
#if USE_MSG_THREAD
        OutputDebugStringA("PostMessage to begin\n");
        ::PostMessage(pop_hwnd_, WIN_MSG_TEST_POST_MSG, 0, 0);
        OutputDebugStringA("PostMessage finished\n");
#endif
      }
      if (LOWORD(wparam) == ID_BTN_ASYNC_SEND) {
#if USE_MSG_THREAD
        OutputDebugStringA("SendMessage to begin\n");
        //::SendMessage(GetThreadWndHandel(), WIN_MSG_TEST_SEND_MSG, 0, 0);
        //::SendNotifyMessage(GetThreadWndHandel(), WIN_MSG_TEST_SEND_MSG, 0, 0);
        SendMessageCallback(GetThreadWndHandel(), WIN_MSG_TEST_SEND_MSG, 0, 0, SendMessageAsyncCallback,
                            reinterpret_cast<ULONG_PTR>(kThreadFrameName));
        OutputDebugStringA("SendMessage finished\n");
#endif
      } else if (LOWORD(wparam) == ID_BTN_ASYNC_POST) {
#if USE_MSG_THREAD
        OutputDebugStringA("PostMessage to begin\n");
        ::PostMessage(GetThreadWndHandel(), WIN_MSG_TEST_POST_MSG, 0, 0);
        OutputDebugStringA("PostMessage finished\n");
#endif
      }
      break;
    }
    case WM_CLOSE: {
      if (pop_frame && ::IsWindow(pop_hwnd_)) {
        pop_frame->Close();
      }
      PostQuitMessage(0);
      break;
    }
  }
  return DuiWindow::HandleMessage(msg, wparam, lparam);
}
