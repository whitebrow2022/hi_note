#pragma once

#include <QList>
#include <QObject>
#include <QScreen>

#include "tray.h"

class TrayImpl : public QObject {
  Q_OBJECT

 public:
  explicit TrayImpl(QObject* parent = nullptr);
  ~TrayImpl() override;

 public:
  virtual void Show() = 0;
  virtual void Hide() = 0;
  virtual void TestTrayIcon() = 0;

 protected:
  virtual void UpdateTrayIcon() = 0;

 private:
  void HandleScreenChanged();
  void ConnectScreenChangedSignal();

 private slots:
  void OnPhysicalDotsPerInchChanged(qreal dpi);
  void OnLogicalDotsPerInchChanged(qreal dpi);
  void OnGeometryChanged(const QRect& geometry);
  void OnVirtualGeometryChanged(const QRect& rect);

  void OnScreenAdded(QScreen* screen);
  void OnScreenRemoved(QScreen* screen);

 private:
  QList<QMetaObject::Connection> screen_changed_connection_list_;
};
