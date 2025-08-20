#include <Windows.h>

//
#include "not_main_thread_frame.h"
#include "win_msg_frame.h"
#include "win_msg_util.h"

HWND thread_wnd_handle_{nullptr};

HWND GetThreadWndHandel() { return thread_wnd_handle_; }

DWORD WINAPI ThreadFunc(LPVOID /*param*/) {
  NotMainThreadFrame frame;
  frame.Exec();
  thread_wnd_handle_ = frame.GetHwnd();

  MSG msg;
  while (GetMessage(&msg, nullptr, 0, 0)) {
    TranslateMessage(&msg);
    DispatchMessage(&msg);
  }

  return 0;
}

int WINAPI WinMain(HINSTANCE /*hinst*/, HINSTANCE, LPSTR, int) {
  WinMsgFrame main_frame;

  main_frame.Exec();

#if USE_MSG_THREAD
  DWORD thread_id;
  HANDLE thread_handle = CreateThread(nullptr, 0, ThreadFunc, nullptr, 0, &thread_id);
#endif

  MSG msg;
  while (GetMessage(&msg, nullptr, 0, 0)) {
    TranslateMessage(&msg);
    DispatchMessage(&msg);
  }

#if USE_MSG_THREAD
  WaitForSingleObject(thread_handle, INFINITE);
  CloseHandle(thread_handle);
#endif

  return 0;
}
