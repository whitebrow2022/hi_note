#pragma once

#include "tray_impl.h"

// qt headers
#include <QAction>
#include <QSystemTrayIcon>

// app
#include "qt_tray_menu.h"

class QtTrayImpl : public TrayImpl {
  Q_OBJECT

 public:
  explicit QtTrayImpl(QObject* parent = nullptr);
  ~QtTrayImpl();

 public:
  void Show() override;
  void Hide() override;

  void TestTrayIcon() override;

 protected:
  void UpdateTrayIcon() override;

 private:
  QSystemTrayIcon tray_icon_;
  QtTrayMenu tray_menu_;
  QAction* exit_action_{nullptr};

  // icon
  QSize init_icon_size_;
  QSize last_icon_size_;
  void* tray_hicon_{nullptr};
  QString icon_tooltip_content_;
};
