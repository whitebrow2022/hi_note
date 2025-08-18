#include <QApplication>

#include "main_window.h"

//
#include <QDir>

// spdlog
#include "spdlog_wrapper/log/logger.h"

int main(int argc, char *argv[]) {
  QApplication app(argc, argv);

  QString log_full_path = QApplication::applicationDirPath() + QDir::separator() + "hello_qt.log";
  SPDLOG_WRAPPER::SpdLogLogger::GetInstance()->InitLog(log_full_path.toStdString());

  MainWindow window;
  window.show();

  auto ret = app.exec();

  SPDLOG_WRAPPER::SpdLogLogger::GetInstance()->UnInitLog();

  return ret;
}
