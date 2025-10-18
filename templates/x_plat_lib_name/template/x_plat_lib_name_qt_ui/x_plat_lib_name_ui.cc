#include <QApplication>
#include <QDateTime>
#include <QDebug>
#include <QDir>
#include <QSettings>
#include <QStandardPaths>
#include <QTranslator>

#include "x_plat_lib_name_base/log/logger.h"
#include "x_plat_lib_name_biz_manager.h"
#include "x_plat_lib_name_lang_manager.h"
#include "x_plat_lib_name_ui_export.h"
#include "x_plat_lib_name_ui_frame.h"

extern "C" {
X_PLAT_LIB_NAME_UI_API int XPlatLibNameRun(int /*argc*/, char* /*argv*/[], const char* biz_json,
                                           const char* lang_json) {
  qInfo() << "[x_plat_lib_name] x_plat_lib_name_app start:";

  if (biz_json) {
    XPlatLibNameBizManager::GetInstance().SetBizJson(biz_json);
  }
  if (lang_json) {
    XPlatLibNameLangManager::GetInstance().SetLangJson(lang_json);
  }

  QLocale systemLocale = QLocale::system();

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

  XPlatLibNameFrame* w = new XPlatLibNameFrame();
  w->show();

  QObject::connect(qApp, &QApplication::aboutToQuit, []() {
    // exit app
    qInfo() << "[x_plat_lib_name] x_plat_lib_name_app about to quit!";
  });

  int ret = qApp->exec();

  return ret;
}
}
