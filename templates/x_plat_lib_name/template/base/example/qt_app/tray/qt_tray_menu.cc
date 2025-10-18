#include "qt_tray_menu.h"

// base
#include "x_plat_lib_name_base/log/logger.h"

namespace {
constexpr const char kTrayMenuStyle[] = R"(
QtTrayMenu {
  background: rgba(50, 53, 59, 1);
  border: 1px solid rgba(255, 255, 255, 0.12);
  border-radius: 8px;
  color: rgba(255, 255, 255, 1);
  font: 25 14px \"Microsoft YaHei\";
  padding: 8px;
}
QtTrayMenu::item {
  height: 20px;
  padding-top: 8px;
  padding-bottom: 8px;
  padding-left: 8px;
  padding-right: 24px;
}
QtTrayMenu::item:selected {
  background: rgba(255, 255, 255, 0.04);
  border-radius: 4px;
}
QtTrayMenu::item:pressed {
  background: rgba(255, 255, 255, 0.08);
  border-radius: 4px;
}
)";
}  // namespace

QtTrayMenu::QtTrayMenu(QWidget* parent) : QMenu(parent) {
  auto flags = this->windowFlags();
  this->setWindowFlags(flags | Qt::FramelessWindowHint | Qt::NoDropShadowWindowHint | Qt::WindowStaysOnTopHint);
  this->setStyleSheet(kTrayMenuStyle);
  this->setAttribute(Qt::WA_TranslucentBackground);

  connect(this, &QMenu::aboutToShow, this, &QtTrayMenu::OnAboutToShow);
}

void QtTrayMenu::showEvent(QShowEvent* event) {
  LOG_TRACE() << "";
  QMenu::showEvent(event);
}

void QtTrayMenu::OnAboutToShow() {
  LOG_TRACE() << "";
  activateWindow();
}
