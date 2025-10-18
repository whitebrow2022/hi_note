#include "tray.h"

#include "qt_tray_impl.h"
#include "tray_impl.h"

namespace {
QtTrayImpl* tray_impl;
}

Tray& Tray::GetInstance() {
  static Tray inst;
  return inst;
}

void Tray::Start() {
  if (tray_impl) {
    tray_impl->Show();
  }
}
void Tray::Stop() {
  if (tray_impl) {
    tray_impl->Hide();
  }
}

void Tray::TestTrayIcon() {
  if (tray_impl) {
    tray_impl->TestTrayIcon();
  }
}

Tray::~Tray() {
  if (tray_impl) {
    tray_impl->deleteLater();
  }
  tray_impl = nullptr;
}
Tray::Tray() { tray_impl = new QtTrayImpl(this); }
