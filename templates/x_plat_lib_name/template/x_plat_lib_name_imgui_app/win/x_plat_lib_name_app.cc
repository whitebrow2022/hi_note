#include "dui_application.h"

// headers ui
#include "x_plat_lib_name_frame.h"

// headers base
#include "x_plat_lib_name_base/log/logger.h"
#include "x_plat_lib_name_base/string/string_util.h"

int WINAPI WinMain(_In_ HINSTANCE inst, _In_opt_ HINSTANCE /*prev_instance*/, _In_ LPSTR /*cmd_line*/,
                   _In_ int /*cmd_show*/) {
  WCHAR path[MAX_PATH];
  GetModuleFileNameW(NULL, path, MAX_PATH);
  std::wstring exe_path(path);
  std::wstring exe_dir_path = exe_path.substr(0, exe_path.find_last_of(L"\\"));
  // Init Log
  std::string u8_exe_dir_path = X_PLAT_LIB_NAME_BASE::StringUtil::Utf16ToUtf8(exe_dir_path);
  std::string log_full_path = u8_exe_dir_path + "\\x_plat_lib_name_imgui_app.log";
  X_PLAT_LIB_NAME_BASE::Logger::GetInstance()->InitLog(log_full_path);

  DuiApplication::SetResourceInstance(inst);

  XPlatLibNameFrame* frame = nullptr;
  do {
    HRESULT hr = ::CoInitialize(nullptr);
    if (FAILED(hr)) {
      break;
    }

    frame = new XPlatLibNameFrame();
    if (frame == nullptr) {
      break;
    }
    frame->Create(nullptr, TEXT("XPlatLibNameImGuiApp"), WS_OVERLAPPEDWINDOW, WS_EX_WINDOWEDGE, 100, 100, 1280, 800);

    // Main loop
    bool done = false;
    while (!done) {
      // Poll and handle messages (inputs, window resize, etc.)
      // See the WndProc() function below for our to dispatch events to the
      // Win32 backend.
      MSG msg;
      while (::PeekMessage(&msg, nullptr, 0U, 0U, PM_REMOVE)) {
        ::TranslateMessage(&msg);
        ::DispatchMessage(&msg);
        if (msg.message == WM_QUIT) {
          done = true;
        }
      }
      if (done) {
        break;
      }

      frame->RenderFrame();
    }

    ::CoUninitialize();
  } while (false);

  if (frame) {
    delete frame;
  }

  X_PLAT_LIB_NAME_BASE::Logger::GetInstance()->UnInitLog();
  return 0;
}
