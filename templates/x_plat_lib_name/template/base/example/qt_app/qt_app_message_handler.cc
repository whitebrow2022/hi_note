#include "qt_app_message_handler.h"

// qt headers
#include <QApplication>
#include <QDateTime>
#include <QDebug>
#include <QDir>
#include <QJsonArray>
#include <QJsonDocument>
#include <QJsonObject>
#include <QJsonParseError>
#include <QSettings>
#include <QStandardPaths>

#include "x_plat_lib_name_base/log/logger.h"

namespace {

void MessageHandler(QtMsgType type, const QMessageLogContext& context, const QString& msg) {
  std::string local_msg = msg.toStdString();
  std::string file_name = context.file ? context.file : "";
  std::string function_name = context.function ? context.function : "";

  X_PLAT_LIB_NAME_BASE::Logger::LogLevel log_level = X_PLAT_LIB_NAME_BASE::Logger::LogLevel::kTraceLogLevel;
  switch (type) {
    case QtDebugMsg:
      log_level = X_PLAT_LIB_NAME_BASE::Logger::LogLevel::kDebugLogLevel;
      break;
    case QtInfoMsg:
      log_level = X_PLAT_LIB_NAME_BASE::Logger::LogLevel::kInfoLogLevel;
      break;
    case QtWarningMsg:
      log_level = X_PLAT_LIB_NAME_BASE::Logger::LogLevel::kWarnLogLevel;
      break;
    case QtCriticalMsg: {
      log_level = X_PLAT_LIB_NAME_BASE::Logger::LogLevel::kCriticalLogLevel;
    } break;
    case QtFatalMsg:
      log_level = X_PLAT_LIB_NAME_BASE::Logger::LogLevel::kErrorLogLevel;
      break;
    default:
      break;
  }

  X_PLAT_LIB_NAME_BASE::Logger::GetInstance()->Log(log_level, file_name, context.line, function_name, local_msg);
}
}  // namespace

void QtAppMessageHandler::InstallMessageHandler() { qInstallMessageHandler(MessageHandler); }

void QtAppMessageHandler::UnInstallMessageHandler() { qInstallMessageHandler(nullptr); }
