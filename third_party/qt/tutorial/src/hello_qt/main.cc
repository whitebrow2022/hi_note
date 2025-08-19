#include <QApplication>

#include "main_window.h"

//
#include <QDir>

// spdlog
#include "spdlog_wrapper/log/logger.h"

namespace {
void MessageHandler(QtMsgType type, const QMessageLogContext& context, const QString& msg) {
  std::string local_msg = msg.toStdString();
  std::string file_name = context.file ? context.file : "";
  std::string function_name = context.function ? context.function : "";

  SPDLOG_WRAPPER::SpdLogLogger::LogLevel log_level = SPDLOG_WRAPPER::SpdLogLogger::kTraceLogLevel;
  switch (type) {
    case QtDebugMsg:
      log_level = SPDLOG_WRAPPER::SpdLogLogger::kDebugLogLevel;
      break;
    case QtInfoMsg:
      log_level = SPDLOG_WRAPPER::SpdLogLogger::kInfoLogLevel;
      break;
    case QtWarningMsg:
      log_level = SPDLOG_WRAPPER::SpdLogLogger::kWarnLogLevel;
      break;
    case QtCriticalMsg: {
      log_level = SPDLOG_WRAPPER::SpdLogLogger::kCriticalLogLevel;
    } break;
    case QtFatalMsg:
      log_level = SPDLOG_WRAPPER::SpdLogLogger::kErrorLogLevel;
      break;
    default:
      break;
  }

  SPDLOG_WRAPPER::SpdLogLogger::GetInstance()->Log(log_level, file_name, context.line, function_name, local_msg);
}

void InstallMessageHandler() { qInstallMessageHandler(MessageHandler); }

void UnInstallMessageHandler() { qInstallMessageHandler(nullptr); }
}  // namespace

int main(int argc, char* argv[]) {
  QApplication app(argc, argv);

  QString log_full_path = QApplication::applicationDirPath() + QDir::separator() + "hello_qt.log";
  SPDLOG_WRAPPER::SpdLogLogger::GetInstance()->InitLog(log_full_path.toStdString());
  InstallMessageHandler();

  MainWindow window;
  window.show();

  auto ret = app.exec();

  UnInstallMessageHandler();
  SPDLOG_WRAPPER::SpdLogLogger::GetInstance()->UnInitLog();

  return ret;
}
