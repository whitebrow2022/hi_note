#include <QApplication>
#include <QDateTime>
#include <QDebug>
#include <QDir>
#include <QIcon>
#include <QLibrary>
#include <QProcess>
#include <QSettings>
#include <QStandardPaths>
#include <QTranslator>

// base
#include "x_plat_lib_name_base/log/logger.h"
#include "x_plat_lib_name_qt_common/archive/process_7z_worker.h"

// app
#include "qt_app_message_handler.h"

namespace {
void InstallLogger() {
  QString app_data_dir = QApplication::applicationDirPath();
#if defined(Q_OS_MAC)
  app_data_dir = QStandardPaths::writableLocation(QStandardPaths::AppDataLocation);
#endif
  QString log_dir = QString("%1/log").arg(app_data_dir);
  QString log_path = QString("%1/qt_app.log").arg(log_dir);
  QDir log_qdir(log_dir);
  if (!log_qdir.exists()) {
    log_qdir.mkpath(".");
  }

  std::string log_full_path = log_path.toStdString();
  X_PLAT_LIB_NAME_BASE::Logger::GetInstance()->InitLog(log_full_path);
  QtAppMessageHandler::InstallMessageHandler();
  X_PLAT_LIB_NAME_QT_COMMON::Process7zWorker::Init();
}

void UnInstallLogger() {
  QtAppMessageHandler::UnInstallMessageHandler();
  X_PLAT_LIB_NAME_BASE::Logger::GetInstance()->UnInitLog();
  X_PLAT_LIB_NAME_QT_COMMON::Process7zWorker::UnInit();
}
}  // namespace

extern "C" {
int XPlatLibNameRun(int argc, char* argv[]);
}
int main(int argc, char* argv[]) {
#if QT_VERSION >= QT_VERSION_CHECK(6, 8, 0)
  // High-DPI scaling is always enabled.
#else
  // enable high dpi support
  QGuiApplication::setAttribute(Qt::AA_EnableHighDpiScaling);
#endif
  // QGuiApplication::setAttribute(Qt::AA_UseHighDpiPixmaps);
  QGuiApplication::setHighDpiScaleFactorRoundingPolicy(Qt::HighDpiScaleFactorRoundingPolicy::PassThrough);

  QApplication app(argc, argv);
#if defined(HAVE_WINDOWS_ICO)
  app.setWindowIcon(QIcon(":/x_plat_lib_name_base_app_logo.ico"));
#endif

  InstallLogger();

  int ret = 0;

  ret = XPlatLibNameRun(argc, argv);

  UnInstallLogger();

  return ret;
}
