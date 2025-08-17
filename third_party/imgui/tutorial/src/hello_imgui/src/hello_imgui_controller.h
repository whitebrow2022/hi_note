#pragma once

#include <memory>
#include <string>

class HelloImguiWindow;
class HelloImguiController {
 public:
  HelloImguiController();
  ~HelloImguiController();

  HelloImguiController(const HelloImguiController&) = delete;
  HelloImguiController& operator=(const HelloImguiController&) = delete;

 public:
  void RenderFrame();

 private:
  std::unique_ptr<HelloImguiWindow> imgui_window_;
};
