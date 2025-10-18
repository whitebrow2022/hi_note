#pragma once

class XPlatLibNameImguiWindow {
 public:
  XPlatLibNameImguiWindow();
  ~XPlatLibNameImguiWindow();

  XPlatLibNameImguiWindow(const XPlatLibNameImguiWindow&) = delete;
  XPlatLibNameImguiWindow& operator=(const XPlatLibNameImguiWindow&) = delete;

 public:
  void RenderFrame();

 private:
  void OnButtonClick(int button_id);
};
