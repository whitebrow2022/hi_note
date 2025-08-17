#pragma once

class HelloImguiWindow {
 public:
  HelloImguiWindow();
  ~HelloImguiWindow();

  HelloImguiWindow(const HelloImguiWindow&) = delete;
  HelloImguiWindow& operator=(const HelloImguiWindow&) = delete;

 public:
  void RenderFrame();

 private:
  void OnButtonClick(int button_id);
};
