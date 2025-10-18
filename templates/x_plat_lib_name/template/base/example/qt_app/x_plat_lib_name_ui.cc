#include <QApplication>
#include <QDateTime>
#include <QDebug>
#include <QDir>
#include <QSettings>
#include <QStandardPaths>
#include <QTranslator>

// base
#include "x_plat_lib_name_base/log/logger.h"

// app
#include "tray/tray.h"
#include "x_plat_lib_name_ui_frame.h"

extern "C" {
int XPlatLibNameRun(int /*argc*/, char* /*argv*/[]) {
  qInfo() << "[x_plat_lib_name] x_plat_lib_name_app start:";

  QLocale systemLocale = QLocale::system();

  LOG_INFO() << "locale: " << systemLocale.name().toStdString() << "; language: " << systemLocale.language();
  if (systemLocale.country() == QLocale::China) {
    LOG_INFO() << "country is china";
  }
  bool is_cn = false;
  if (systemLocale.language() == QLocale::Chinese) {
    if (systemLocale.script() == QLocale::SimplifiedChineseScript) {
      LOG_INFO() << " hit SimplifiedChineseScript";
    }
    LOG_INFO() << " hit Chinese language";
    is_cn = true;
  }

  QTranslator translator;
  QString qm_name = ":/translations/ui_zh_CN.qm";
  if (!is_cn) {
    qm_name = ":/translations/ui_en_US.qm";
  }
  if (translator.load(qm_name)) {
    qApp->installTranslator(&translator);
  }

  Tray::GetInstance().Start();
  XPlatLibNameFrame* w = new XPlatLibNameFrame();
  w->show();

  QObject::connect(qApp, &QApplication::aboutToQuit, []() {
    // exit app
    qInfo() << "[x_plat_lib_name] x_plat_lib_name_app about to quit!";
  });

  int ret = qApp->exec();
  Tray::GetInstance().Stop();

  return ret;
}
}
