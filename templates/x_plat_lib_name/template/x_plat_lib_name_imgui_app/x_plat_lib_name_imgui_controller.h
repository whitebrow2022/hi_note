#pragma once

#include <memory>
#include <string>

class XPlatLibNameImguiWindow;
class XPlatLibNameImguiController {
 public:
  XPlatLibNameImguiController();
  ~XPlatLibNameImguiController();

  XPlatLibNameImguiController(const XPlatLibNameImguiController&) = delete;
  XPlatLibNameImguiController& operator=(const XPlatLibNameImguiController&) = delete;

 public:
  void RenderFrame();

 private:
  std::unique_ptr<XPlatLibNameImguiWindow> imgui_window_;
};
