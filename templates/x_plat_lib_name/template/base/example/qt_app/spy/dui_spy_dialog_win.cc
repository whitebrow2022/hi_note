#include "dui_spy_dialog_win.h"

#include <QJsonDocument>
#include <QWidget>

//
#include "x_plat_lib_name_base/string/string_util.h"

//
#include "spy_util.h"

DuiSpyDialog::DuiSpyDialog() {}
DuiSpyDialog::~DuiSpyDialog() {}

void DuiSpyDialog::OnFoundWindowAccepted() {
  // X_PLAT_LIB_NAME_WIN_UIKIT::DuiWindowFinder::OnFoundWindowAccepted();
  auto resp_info = GetRespInfo();
  auto hook_info = InjectDll(static_cast<HWND>(resp_info.found_window_hwnd));
  QString hook_ret_str =
      QString("result: %1\r\n").arg(hook_info.result ? "true" : "false") +
      QString("err_msg: %1\r\n").arg(hook_info.err_msg) + QString("window_title: %1\r\n").arg(hook_info.window_title) +
      QString("window_class: %1\r\n").arg(hook_info.window_class) + QString("exe_path: %1\r\n").arg(hook_info.exe_path);
  SetMoreStatusInfo(hook_ret_str.toStdWString());

  //
  AcceptedInformationInfo information;
  information.success = hook_info.result;
  //
  information.title = QWidget::tr("Hook Result Title").toStdWString();
  information.content = QWidget::tr("Hook Result Content")
                            .arg(hook_info.exe_path)
                            .arg(QWidget::tr((information.success ? "success" : "failed")))
                            .toStdWString();
  RespToAccepted(information);
}
void DuiSpyDialog::OnWindowFinding() {
  auto resp_info = GetRespInfo();
  auto process_window_info = GetProcessWindowInfo(static_cast<HWND>(resp_info.found_window_hwnd));
  QString ret_str = QString("window_title: %1\r\n").arg(process_window_info.window_title) +
                    QString("window_class: %1\r\n").arg(process_window_info.window_class) +
                    QString("exe_path: %1\r\n").arg(process_window_info.exe_path);
  SetMoreStatusInfo(ret_str.toStdWString());
}
void DuiSpyDialog::OnWindowFound() {}
