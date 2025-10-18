#pragma once

#include <memory>
#include <string>

class ImguiWindow;
class ImguiController {
 public:
  ImguiController();
  ~ImguiController();

  ImguiController(const ImguiController&) = delete;
  ImguiController& operator=(const ImguiController&) = delete;

 public:
  void RenderFrame();

 private:
  std::unique_ptr<ImguiWindow> imgui_window_;
};
