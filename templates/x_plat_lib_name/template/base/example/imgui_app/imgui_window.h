#pragma once

class ImguiWindow {
 public:
  ImguiWindow();
  ~ImguiWindow();

  ImguiWindow(const ImguiWindow&) = delete;
  ImguiWindow& operator=(const ImguiWindow&) = delete;

 public:
  void RenderFrame();

 private:
  void OnButtonClick(int button_id);
};
