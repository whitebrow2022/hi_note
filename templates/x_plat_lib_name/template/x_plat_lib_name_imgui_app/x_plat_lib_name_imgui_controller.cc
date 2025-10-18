#include "x_plat_lib_name_imgui_controller.h"

#include "x_plat_lib_name_imgui_window.h"

XPlatLibNameImguiController::XPlatLibNameImguiController()
    : imgui_window_(std::make_unique<XPlatLibNameImguiWindow>()) {}
XPlatLibNameImguiController::~XPlatLibNameImguiController() {}

void XPlatLibNameImguiController::RenderFrame() { imgui_window_->RenderFrame(); }
