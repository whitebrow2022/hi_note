#include "imgui_controller.h"

#include "imgui_window.h"

ImguiController::ImguiController() : imgui_window_(std::make_unique<ImguiWindow>()) {}
ImguiController::~ImguiController() {}

void ImguiController::RenderFrame() { imgui_window_->RenderFrame(); }
