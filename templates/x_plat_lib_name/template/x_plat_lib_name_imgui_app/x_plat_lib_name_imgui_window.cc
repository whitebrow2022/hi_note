#include "x_plat_lib_name_imgui_window.h"

#include "imgui.h"
#include "x_plat_lib_name_base/log/logger.h"
#include "x_plat_lib_name_core_application.h"

namespace {
#define IMGUI_WINDOW_BUTTON_ITEM_ENUM_VALUES \
  ITEM_ENUM_VALUE(Execute)                   \
  ITEM_ENUM_VALUE(OpenLogFolder)             \
  ITEM_ENUM_VALUE(About)                     \
  ITEM_ENUM_VALUE(Exit)                      \
  ITEM_ENUM_VALUE(Count)

#ifdef ITEM_ENUM_VALUE
#undef ITEM_ENUM_VALUE
#endif
#define ITEM_ENUM_VALUE(item_value) item_value,
enum ImguiWindowButtonIdEnum { IMGUI_WINDOW_BUTTON_ITEM_ENUM_VALUES };
#undef ITEM_ENUM_VALUE

#ifdef ITEM_ENUM_VALUE
#undef ITEM_ENUM_VALUE
#endif
#define ITEM_ENUM_VALUE(item_value) \
  case (item_value): {              \
    return #item_value;             \
  }
#define MAKE_ENUM_CASES                    \
  IMGUI_WINDOW_BUTTON_ITEM_ENUM_VALUES     \
  default: {                               \
    return "unknown imgui button id enum"; \
  }
const char* ImguiWindowButtonIdEnumToDesc(int id_enum) {
  switch (id_enum) { MAKE_ENUM_CASES }
}
}  // namespace

XPlatLibNameImguiWindow::XPlatLibNameImguiWindow() {}
XPlatLibNameImguiWindow::~XPlatLibNameImguiWindow() {}

void XPlatLibNameImguiWindow::RenderFrame() {
  ImGuiIO& io = ImGui::GetIO();
  ImVec2 main_window_size = io.DisplaySize;
  ImGui::SetNextWindowSize(main_window_size);
  ImGui::SetNextWindowPos(ImGui::GetMainViewport()->GetCenter(), ImGuiCond_Always, ImVec2(0.5f, 0.5f));
  ImGuiWindowFlags window_flags = ImGuiWindowFlags_NoMove | ImGuiWindowFlags_NoCollapse;
  ImGui::Begin("Home", nullptr, window_flags);

  ImVec2 view_size = ImGui::GetWindowSize();
  float view_center_x = view_size.x * 0.5f;
  float button_height = ImGui::GetFontSize() * 1.5f;

  float total_item_height = static_cast<int>(ImguiWindowButtonIdEnum::Count) * button_height;
  float cursor_y_start = (view_size.y - total_item_height) * 0.5f;
  ImGui::SetCursorPosY(cursor_y_start);
  constexpr const int button_count = static_cast<int>(ImguiWindowButtonIdEnum::Count);
  for (int i = 0; i < button_count; i++) {
    const char* button_label = ImguiWindowButtonIdEnumToDesc(i);
    ImVec2 button_size = ImGui::CalcTextSize(button_label);
    ImGui::SetCursorPosX(view_center_x - button_size.x * 0.5f);
    if (ImGui::Button(button_label)) {
      OnButtonClick(i);
    }
  }

  ImGui::End();
}

void XPlatLibNameImguiWindow::OnButtonClick(int button_id) {
  switch (button_id) {
    case ImguiWindowButtonIdEnum::Execute: {
    } break;
    case ImguiWindowButtonIdEnum::OpenLogFolder: {
      std::string log_folder_path = X_PLAT_LIB_NAME_BASE::Logger::GetInstance()->GetLogFolder();
      if (XPlatLibNameCoreApplication::OpenFolder(log_folder_path)) {
        LOG_INFO() << " open log folder success";
      } else {
        LOG_WARN() << " open log folder failed";
      }
    } break;
    case ImguiWindowButtonIdEnum::About: {
    } break;
    case ImguiWindowButtonIdEnum::Exit: {
      XPlatLibNameCoreApplication::Quit();
    } break;
    default:
      break;
  }
}
