#include "hello_imgui_controller.h"

#include "hello_imgui_window.h"

HelloImguiController::HelloImguiController() : imgui_window_(std::make_unique<HelloImguiWindow>()) {}
HelloImguiController::~HelloImguiController() {}

void HelloImguiController::RenderFrame() { imgui_window_->RenderFrame(); }
