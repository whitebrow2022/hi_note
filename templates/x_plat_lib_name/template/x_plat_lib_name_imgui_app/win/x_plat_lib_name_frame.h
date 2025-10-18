#pragma once

#include <memory>
#include <string>

#include "dui_window.h"

std::wstring Utf8ToUtf16(const std::string &utf8_str);

struct FrameD3DData;
class XPlatLibNameImguiController;
class XPlatLibNameFrame : public DuiWindow {
 public:
  XPlatLibNameFrame();
  ~XPlatLibNameFrame();

  void RenderFrame();

 private:
  LPCTSTR GetWindowClassName() const override { return TEXT("XPlatLibNameImGuiFrame"); }
  UINT GetClassStyle() const override { return CS_CLASSDC; }

  LRESULT HandleMessage(UINT msg, WPARAM w_param, LPARAM l_param) override;
  void OnFinalMessage(HWND /*hwnd*/) override {}
  bool OnCommand(WPARAM w_param, LPARAM l_param, LRESULT &l_res);  // NOLINT

  void Init();
  void UnInit();

 private:
  bool CreateDeviceD3D(HWND hWnd);
  void CleanupDeviceD3D();
  void ResetDevice();

 private:
  std::unique_ptr<FrameD3DData> d3d_data_;
  bool inited_{false};

  std::unique_ptr<XPlatLibNameImguiController> imgui_controller_;
};
