#include "x_plat_lib_name_frame.h"

// imgui
#include <d3d9.h>
#include <tchar.h>

#include "imgui.h"
#include "imgui_impl_dx9.h"
#include "imgui_impl_win32.h"
#include "x_plat_lib_name_common.h"

// headers base
#include "x_plat_lib_name_base/log/logger.h"
#include "x_plat_lib_name_base/string/string_util.h"

// imgui common
#include "x_plat_lib_name_imgui_controller.h"

#if !USE_IMGUI_MENU
#define ID_VIEW_EXIT 9001
#define ID_HELP_ABOUT 9002
#define ID_OPEN_LOG_FOLDER 9003
#endif

struct FrameD3DData {
  LPDIRECT3D9 d3d = nullptr;
  LPDIRECT3DDEVICE9 d3d_device = nullptr;
  D3DPRESENT_PARAMETERS d3d_params = {};
  bool show_demo_window = true;
  bool show_another_window = false;
  ImVec4 clear_color = ImVec4(0.45f, 0.55f, 0.60f, 1.00f);
  UINT resize_width{0};
  UINT resize_height{0};
};

XPlatLibNameFrame::XPlatLibNameFrame() {
  d3d_data_ = std::make_unique<FrameD3DData>();
  imgui_controller_ = std::make_unique<XPlatLibNameImguiController>();
}
XPlatLibNameFrame::~XPlatLibNameFrame() { UnInit(); }

void XPlatLibNameFrame::RenderFrame() {
  // Handle window resize (we don't resize directly in the WM_SIZE handler)
  if (d3d_data_->resize_width != 0 && d3d_data_->resize_height != 0) {
    d3d_data_->d3d_params.BackBufferWidth = d3d_data_->resize_width;
    d3d_data_->d3d_params.BackBufferHeight = d3d_data_->resize_height;
    d3d_data_->resize_width = d3d_data_->resize_height = 0;
    ResetDevice();
  }

  ImGuiIO& io = ImGui::GetIO();

  // Start the Dear ImGui frame
  ImGui_ImplDX9_NewFrame();
  ImGui_ImplWin32_NewFrame();
  ImGui::NewFrame();

#if 1
  imgui_controller_->RenderFrame();
#else
  // 1. Show the big demo window (Most of the sample code is in
  // ImGui::ShowDemoWindow()! You can browse its code to learn more about Dear
  // ImGui!).
  if (d3d_data_->show_demo_window) {
    ImGui::ShowDemoWindow(&d3d_data_->show_demo_window);
  }

  // 2. Show a simple window that we create ourselves. We use a Begin/End pair
  // to create a named window.
  {
    static float f = 0.0f;
    static int counter = 0;

    ImGui::Begin("Hello, world!");  // Create a window called "Hello, world!"
                                    // and append into it.

    ImGui::Text("This is some useful text.");  // Display some text (you can use
                                               // a format strings too)
    ImGui::Checkbox("Demo Window",
                    &d3d_data_->show_demo_window);  // Edit bools storing our
                                                    // window open/close state
    ImGui::Checkbox("Another Window", &d3d_data_->show_demo_window);

    ImGui::SliderFloat("float", &f, 0.0f,
                       1.0f);  // Edit 1 float using a slider from 0.0f to 1.0f
    ImGui::ColorEdit3("clear color",
                      reinterpret_cast<float*>(&d3d_data_->clear_color));  // Edit 3 floats representing a color

    if (ImGui::Button("Button"))  // Buttons return true when clicked (most
                                  // widgets return true when edited/activated)
      counter++;
    ImGui::SameLine();
    ImGui::Text("counter = %d", counter);

    ImGui::Text("Application average %.3f ms/frame (%.1f FPS)", 1000.0f / io.Framerate, io.Framerate);
    ImGui::End();
  }

  // 3. Show another simple window.
  if (d3d_data_->show_another_window) {
    ImGui::Begin("Another Window",
                 &d3d_data_->show_another_window);  // Pass a pointer to our
                                                    // bool variable (the
    // window will have a closing button that will
    // clear the bool when clicked)
    ImGui::Text("Hello from another window!");
    if (ImGui::Button("Close Me")) {
      d3d_data_->show_another_window = false;
    }
    ImGui::End();
  }
#endif

  // Rendering
  ImGui::EndFrame();
  d3d_data_->d3d_device->SetRenderState(D3DRS_ZENABLE, FALSE);
  d3d_data_->d3d_device->SetRenderState(D3DRS_ALPHABLENDENABLE, FALSE);
  d3d_data_->d3d_device->SetRenderState(D3DRS_SCISSORTESTENABLE, FALSE);
  D3DCOLOR clear_col_dx = D3DCOLOR_RGBA((int)(d3d_data_->clear_color.x * d3d_data_->clear_color.w * 255.0f),
                                        (int)(d3d_data_->clear_color.y * d3d_data_->clear_color.w * 255.0f),
                                        (int)(d3d_data_->clear_color.z * d3d_data_->clear_color.w * 255.0f),
                                        (int)(d3d_data_->clear_color.w * 255.0f));
  d3d_data_->d3d_device->Clear(0, nullptr, D3DCLEAR_TARGET | D3DCLEAR_ZBUFFER, clear_col_dx, 1.0f, 0);
  if (d3d_data_->d3d_device->BeginScene() >= 0) {
    ImGui::Render();
    ImGui_ImplDX9_RenderDrawData(ImGui::GetDrawData());
    d3d_data_->d3d_device->EndScene();
  }

  // Update and Render additional Platform Windows
  if (io.ConfigFlags & ImGuiConfigFlags_ViewportsEnable) {
    ImGui::UpdatePlatformWindows();
    ImGui::RenderPlatformWindowsDefault();
  }

  HRESULT result = d3d_data_->d3d_device->Present(nullptr, nullptr, nullptr, nullptr);

  // Handle loss of D3D9 device
  if (result == D3DERR_DEVICELOST && d3d_data_->d3d_device->TestCooperativeLevel() == D3DERR_DEVICENOTRESET) {
    ResetDevice();
  }
}

// Forward declare message handler from imgui_impl_win32.cpp
extern IMGUI_IMPL_API LRESULT ImGui_ImplWin32_WndProcHandler(HWND hwnd, UINT msg, WPARAM w_param, LPARAM l_param);

LRESULT XPlatLibNameFrame::HandleMessage(UINT msg, WPARAM w_param, LPARAM l_param) {
  if (ImGui_ImplWin32_WndProcHandler(GetHwnd(), msg, w_param, l_param)) {
    return true;
  }

  switch (msg) {
    case WM_CREATE: {
      SetIcon(L"IDI_APPICON");
      Init();
    } break;
    case WM_DESTROY: {
      UnInit();

      ::PostQuitMessage(0L);
    } break;
    case WM_SETFOCUS: {
    } break;
    case WM_SIZE: {
      if (w_param == SIZE_MINIMIZED) {
        return 0;
      }
      d3d_data_->resize_width = (UINT)LOWORD(l_param);  // Queue resize
      d3d_data_->resize_height = (UINT)HIWORD(l_param);
      return 0;
    } break;
    case WM_SYSCOMMAND:
      if ((w_param & 0xfff0) == SC_KEYMENU) {  // Disable ALT application menu
        return 0;
      }
      break;
    case WM_DPICHANGED:
      if (ImGui::GetIO().ConfigFlags & ImGuiConfigFlags_DpiEnableScaleViewports) {
        // const int dpi = HIWORD(wParam);
        // printf("WM_DPICHANGED to %d (%.0f%%)\n", dpi, (float)dpi / 96.0f *
        // 100.0f);
        const RECT* suggested_rect = reinterpret_cast<RECT*>(l_param);
        ::SetWindowPos(GetHwnd(), nullptr, suggested_rect->left, suggested_rect->top,
                       suggested_rect->right - suggested_rect->left, suggested_rect->bottom - suggested_rect->top,
                       SWP_NOZORDER | SWP_NOACTIVATE);
      }
      break;
    case WM_COMMAND: {
      LRESULT l_res;
      if (OnCommand(w_param, l_param, l_res)) return l_res;
    } break;
    default:
      break;
  }
  return DuiWindow::HandleMessage(msg, w_param, l_param);
}
bool XPlatLibNameFrame::OnCommand(WPARAM w_param, LPARAM /*l_param*/, LRESULT& /*l_res*/) {  // NOLINT
#if USE_IMGUI_MENU
  (void)w_param;
#else
  switch (LOWORD(w_param)) {
    case ID_HELP_ABOUT: {
      ::MessageBox(GetHwnd(), TEXT("imgui app"), TEXT("XPlatLibNameApp"), MB_ICONINFORMATION);
    } break;
    case ID_VIEW_EXIT: {
      Close();
      return true;
    } break;
    case ID_OPEN_LOG_FOLDER: {
      std::string utf8_log_folder_path = X_PLAT_LIB_NAME_BASE::Logger::GetInstance()->GetLogFolder();
      std::wstring utf16_log_folder_path = X_PLAT_LIB_NAME_BASE::StringUtil::Utf8ToUtf16(utf8_log_folder_path);
      HWND main_dlg_hwnd = GetHwnd();
      HINSTANCE hinst =
          ShellExecuteW(main_dlg_hwnd, L"explore", utf16_log_folder_path.c_str(), nullptr, nullptr, SW_SHOWNORMAL);
      INT_PTR hinst_ret = reinterpret_cast<INT_PTR>(hinst);
      if (hinst_ret > 32) {
        LOG_INFO() << "open log folder by ShellExecuteW success";
      } else {
        LOG_INFO() << "open log folder by ShellExecuteW failed: " << hinst_ret;
      }
      return true;
    } break;
    default:
      break;
  }
#endif
  return false;
}

void XPlatLibNameFrame::Init() {
  LOG_TRACE() << "";

  if (inited_) {
    return;
  }
  inited_ = true;

  // process menu
#if !USE_IMGUI_MENU
  HMENU hmenu = CreateMenu();
  HMENU sub_menu = CreatePopupMenu();
  AppendMenu(sub_menu, MF_STRING, ID_VIEW_EXIT, TEXT("Exit"));
  AppendMenu(sub_menu, MF_STRING, ID_OPEN_LOG_FOLDER, TEXT("Open Log Folder"));
  AppendMenu(hmenu, MF_STRING | MF_POPUP, (UINT_PTR)sub_menu, TEXT("View"));
  sub_menu = CreatePopupMenu();
  AppendMenu(sub_menu, MF_STRING, ID_HELP_ABOUT, TEXT("About"));
  AppendMenu(hmenu, MF_STRING | MF_POPUP, (UINT_PTR)sub_menu, TEXT("Help"));
  SetMenu(GetHwnd(), hmenu);
#endif

  // Initialize Direct3D
  if (!CreateDeviceD3D(GetHwnd())) {
    CleanupDeviceD3D();
    return;
  }

  // Show the window
  ::ShowWindow(GetHwnd(), SW_SHOWDEFAULT);
  ::UpdateWindow(GetHwnd());

  // Setup Dear ImGui context
  IMGUI_CHECKVERSION();
  ImGui::CreateContext();
  ImGuiIO& io = ImGui::GetIO();
  (void)io;
  io.ConfigFlags |= ImGuiConfigFlags_NavEnableKeyboard;  // Enable Keyboard Controls
  io.ConfigFlags |= ImGuiConfigFlags_NavEnableGamepad;   // Enable Gamepad Controls
  io.ConfigFlags |= ImGuiConfigFlags_DockingEnable;      // Enable Docking
  io.ConfigFlags |= ImGuiConfigFlags_ViewportsEnable;    // Enable Multi-Viewport
                                                         // / Platform Windows
  // io.ConfigViewportsNoAutoMerge = true;
  // io.ConfigViewportsNoTaskBarIcon = true;

  // Setup Dear ImGui style
  ImGui::StyleColorsDark();
  // ImGui::StyleColorsLight();

  // When viewports are enabled we tweak WindowRounding/WindowBg so platform
  // windows can look identical to regular ones.
  ImGuiStyle& style = ImGui::GetStyle();
  if (io.ConfigFlags & ImGuiConfigFlags_ViewportsEnable) {
    style.WindowRounding = 0.0f;
    style.Colors[ImGuiCol_WindowBg].w = 1.0f;
  }

  // Setup Platform/Renderer backends
  ImGui_ImplWin32_Init(GetHwnd());
  ImGui_ImplDX9_Init(d3d_data_->d3d_device);

  // Load Fonts
  // - If no fonts are loaded, dear imgui will use the default font. You can
  // also load multiple fonts and use ImGui::PushFont()/PopFont() to select
  // them.
  // - AddFontFromFileTTF() will return the ImFont* so you can store it if you
  // need to select the font among multiple.
  // - If the file cannot be loaded, the function will return a nullptr. Please
  // handle those errors in your application (e.g. use an assertion, or display
  // an error and quit).
  // - The fonts will be rasterized at a given size (w/ oversampling) and stored
  // into a texture when calling ImFontAtlas::Build()/GetTexDataAsXXXX(), which
  // ImGui_ImplXXXX_NewFrame below will call.
  // - Use '#define IMGUI_ENABLE_FREETYPE' in your imconfig file to use Freetype
  // for higher quality font rendering.
  // - Read 'docs/FONTS.md' for more instructions and details.
  // - Remember that in C/C++ if you want to include a backslash \ in a string
  // literal you need to write a double backslash \\ !
  // io.Fonts->AddFontDefault();
  // io.Fonts->AddFontFromFileTTF("c:\\Windows\\Fonts\\segoeui.ttf", 18.0f);
  // io.Fonts->AddFontFromFileTTF("misc/fonts/DroidSans.ttf", 16.0f);
  // io.Fonts->AddFontFromFileTTF("misc/fonts/Roboto-Medium.ttf", 16.0f);
  // io.Fonts->AddFontFromFileTTF("misc/fonts/Cousine-Regular.ttf", 15.0f);
  // ImFont* font =
  // io.Fonts->AddFontFromFileTTF("c:\\Windows\\Fonts\\ArialUni.ttf", 18.0f,
  // nullptr, io.Fonts->GetGlyphRangesJapanese()); IM_ASSERT(font != nullptr);

  // Our state
  d3d_data_->show_demo_window = true;
  d3d_data_->show_another_window = false;
}

void XPlatLibNameFrame::UnInit() {
  LOG_TRACE() << "";

  if (!inited_) {
    return;
  }
  inited_ = false;

  ImGui_ImplDX9_Shutdown();
  ImGui_ImplWin32_Shutdown();
  ImGui::DestroyContext();

  CleanupDeviceD3D();
}

bool XPlatLibNameFrame::CreateDeviceD3D(HWND hWnd) {
  LOG_TRACE() << "";
  if ((d3d_data_->d3d = Direct3DCreate9(D3D_SDK_VERSION)) == nullptr) {
    return false;
  }

  // Create the D3DDevice
  ZeroMemory(&d3d_data_->d3d_params, sizeof(d3d_data_->d3d_params));
  d3d_data_->d3d_params.Windowed = TRUE;
  d3d_data_->d3d_params.SwapEffect = D3DSWAPEFFECT_DISCARD;
  d3d_data_->d3d_params.BackBufferFormat = D3DFMT_UNKNOWN;  // Need to use an explicit format with alpha if needing
                                                            // per-pixel alpha composition.
  d3d_data_->d3d_params.EnableAutoDepthStencil = TRUE;
  d3d_data_->d3d_params.AutoDepthStencilFormat = D3DFMT_D16;
  d3d_data_->d3d_params.PresentationInterval = D3DPRESENT_INTERVAL_ONE;  // Present with vsync
  // g_d3dpp.PresentationInterval = D3DPRESENT_INTERVAL_IMMEDIATE;   // Present
  // without vsync, maximum unthrottled framerate
  if (d3d_data_->d3d->CreateDevice(D3DADAPTER_DEFAULT, D3DDEVTYPE_HAL, hWnd, D3DCREATE_HARDWARE_VERTEXPROCESSING,
                                   &d3d_data_->d3d_params, &d3d_data_->d3d_device) < 0) {
    return false;
  }
  return true;
}

void XPlatLibNameFrame::CleanupDeviceD3D() {
  LOG_TRACE() << "";
  if (d3d_data_->d3d_device) {
    d3d_data_->d3d_device->Release();
    d3d_data_->d3d_device = nullptr;
  }
  if (d3d_data_->d3d) {
    d3d_data_->d3d->Release();
    d3d_data_->d3d = nullptr;
  }
}

void XPlatLibNameFrame::ResetDevice() {
  LOG_TRACE() << "";
  ImGui_ImplDX9_InvalidateDeviceObjects();
  HRESULT hr = d3d_data_->d3d_device->Reset(&d3d_data_->d3d_params);
  if (hr == D3DERR_INVALIDCALL) {
    IM_ASSERT(0);
  }
  ImGui_ImplDX9_CreateDeviceObjects();
}
