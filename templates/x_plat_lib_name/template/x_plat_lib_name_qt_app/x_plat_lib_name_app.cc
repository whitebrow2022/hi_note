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

#include "x_plat_lib_name_base/log/logger.h"

namespace {
void InstallLogger() {
#if USE_X_PLAT_LIB_NAME_UI_STATIC
  QString app_data_dir = QApplication::applicationDirPath();
#else
  QString app_data_dir = QStandardPaths::writableLocation(QStandardPaths::AppDataLocation);
  // QString curr_time_str =
  //     QDateTime::currentDateTime().toString("yyyyMMdd_HHmmss");
  //  QString log_path =
  //      QString("%1/x_plat_lib_name_%2.log").arg(log_dir).arg(curr_time_str);
#endif
  QString log_dir = QString("%1/log").arg(app_data_dir);
  QString log_path = QString("%1/x_plat_lib_name.log").arg(log_dir);
  QDir log_qdir(log_dir);
  if (!log_qdir.exists()) {
    log_qdir.mkpath(".");
  }

  std::string log_full_path = log_path.toStdString();
  X_PLAT_LIB_NAME_BASE::Logger::GetInstance()->InitLog(log_full_path);
}

void UnInstallLogger() { X_PLAT_LIB_NAME_BASE::Logger::GetInstance()->UnInitLog(); }
}  // namespace

namespace {
std::string GenerateLanguageJson() {
  constexpr const char kAppCnLangJson[] = R"(
{
  "app_title_key": "app_title"
}
)";
  constexpr const char kAppOsLangJson[] = R"(
{
  "app_title_key": "app_os_app_title"
}
)";
#if defined(APP_CN_X_APP)
  return kAppCnLangJson;
#elif defined(APP_OS_X_APP)
  return kAppOsLangJson;
#else
  return kAppCnLangJson;
#endif
}
}  // namespace

namespace {
std::string GenerateBizJson() {
  constexpr const char kAppCnBizJson[] = R"(
{
  "biz_name": "app"
}
)";
  constexpr const char kAppOsBizJson[] = R"(
{
  "biz_name": "os_app"
}
)";
#if defined(APP_CN_X_APP)
  return kAppCnBizJson;
#elif defined(APP_OS_X_APP)
  return kAppOsBizJson;
#else
  return kAppCnBizJson;
#endif
}
}  // namespace

#if USE_X_PLAT_LIB_NAME_UI_STATIC
extern "C" {
int XPlatLibNameRun(int argc, char* argv[], const char* biz_json, const char* lang_json);
}
#else
using RunFuncType = int (*)(int argc, char* argv[], const char* biz_json, const char* lang_json);
#endif
int main(int argc, char* argv[]) {
  std::string lang_json = GenerateLanguageJson();
  std::string biz_json = GenerateBizJson();

  QApplication app(argc, argv);
#if defined(HAVE_WINDOWS_ICO)
  app.setWindowIcon(QIcon(":/x_plat_lib_name_app_logo.ico"));
#endif

  InstallLogger();

  int ret = 0;
#if USE_X_PLAT_LIB_NAME_UI_STATIC
  ret = XPlatLibNameRun(argc, argv, biz_json.c_str(), lang_json.c_str());
#else
#if defined(Q_OS_MAC)
  QString libname("x_plat_lib_name_qt_ui.framework/x_plat_lib_name_qt_ui");
#else
  QString libname("x_plat_lib_name_qt_ui.dll");
#endif
  qInfo() << "libanme: " << libname;
  QLibrary runlib(libname);
  if (!runlib.load()) {
    qInfo() << "load " << libname << " lib failed";
    return 0;
  }
  RunFuncType run_fun = (RunFuncType)runlib.resolve("XPlatLibNameRun");
  if (!run_fun) {
    return 0;
  }
  ret = run_fun(argc, argv, biz_json.c_str(), lang_json.c_str());
#endif

  UnInstallLogger();

  return ret;
}
