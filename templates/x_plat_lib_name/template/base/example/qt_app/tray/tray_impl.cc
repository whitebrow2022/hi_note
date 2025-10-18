#include "tray_impl.h"

// qt headers
#include <QApplication>

TrayImpl::TrayImpl(QObject* parent) : QObject(parent) { ConnectScreenChangedSignal(); }
TrayImpl::~TrayImpl() {}

void TrayImpl::HandleScreenChanged() {
  {
    for (auto& connection : screen_changed_connection_list_) {
      disconnect(connection);
    }
    screen_changed_connection_list_.clear();
  }
  ConnectScreenChangedSignal();
  UpdateTrayIcon();
}

void TrayImpl::ConnectScreenChangedSignal() {
  for (QScreen* screen : QGuiApplication::screens()) {
    {
      QMetaObject::Connection connection =
          connect(screen, &QScreen::physicalDotsPerInchChanged, this, &TrayImpl::OnPhysicalDotsPerInchChanged);
      screen_changed_connection_list_.push_back(connection);
    }
    {
      QMetaObject::Connection connection =
          connect(screen, &QScreen::logicalDotsPerInchChanged, this, &TrayImpl::OnLogicalDotsPerInchChanged);
      screen_changed_connection_list_.push_back(connection);
    }
#if 0
    {
      QMetaObject::Connection connection =
          connect(screen, &QScreen::geometryChanged, this, &TrayImpl::OnGeometryChanged);
      screen_changed_connection_list_.push_back(connection);
    }
    {
      QMetaObject::Connection connection =
          connect(screen, &QScreen::virtualGeometryChanged, this, &TrayImpl::OnVirtualGeometryChanged);
      screen_changed_connection_list_.push_back(connection);
    }
#endif
  }
}

void TrayImpl::OnPhysicalDotsPerInchChanged(qreal /*dpi*/) { UpdateTrayIcon(); }
void TrayImpl::OnLogicalDotsPerInchChanged(qreal /*dpi*/) { UpdateTrayIcon(); }
void TrayImpl::OnGeometryChanged(const QRect& /*geometry*/) { UpdateTrayIcon(); }
void TrayImpl::OnVirtualGeometryChanged(const QRect& /*rect*/) { UpdateTrayIcon(); }

void TrayImpl::OnScreenAdded(QScreen* /*screen*/) { HandleScreenChanged(); }
void TrayImpl::OnScreenRemoved(QScreen* /*screen*/) { HandleScreenChanged(); }
