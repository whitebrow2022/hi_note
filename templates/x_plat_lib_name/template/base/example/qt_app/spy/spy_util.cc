#include "spy_util.h"

#include <QString>

//
#if defined(Q_OS_WINDOWS)
#include <Windows.h>
//
#include <Psapi.h>
#endif

//
#include <QFileDialog>
#include <QIcon>
#include <QtWidgets>

//
#include "x_plat_lib_name_base/hook/hook_util.h"
#include "x_plat_lib_name_base/log/logger.h"
#include "x_plat_lib_name_qt_common/json/qjson.h"

#if defined(Q_OS_WINDOWS)
#pragma comment(lib, "Psapi.lib")
#endif

#if defined(Q_OS_WINDOWS)
namespace {
QString GetProcessPath(DWORD processId) {
  wchar_t processPath[MAX_PATH] = {0};
  HANDLE hProcess = OpenProcess(PROCESS_QUERY_INFORMATION | PROCESS_VM_READ, FALSE, processId);

  if (hProcess) {
    if (GetModuleFileNameExW(hProcess, NULL, processPath, sizeof(processPath) / sizeof(wchar_t))) {
      CloseHandle(hProcess);
      return QString::fromStdWString(processPath);
    }
    CloseHandle(hProcess);
  }

  return QString("Unable to retrieve process path.");
}
}  // namespace

ProcessWindowInfo GetProcessWindowInfo(HWND hwnd) {
  ProcessWindowInfo resp;
  wchar_t title[1024] = {0};
  GetWindowTextW(hwnd, title, sizeof(title) / sizeof(wchar_t));
  resp.window_title = QString::fromStdWString(title);
  wchar_t class_name[1024] = {0};
  GetClassNameW(hwnd, class_name, sizeof(class_name) / sizeof(wchar_t));
  resp.window_class = QString::fromStdWString(class_name);

  DWORD process_id = 0;
  GetWindowThreadProcessId(hwnd, &process_id);
  resp.exe_path = GetProcessPath(process_id);
  return resp;
}

ProcessWindowHookInfo InjectDll(HWND hwnd) {
  ProcessWindowHookInfo resp;
  bool result = false;
  QString err_msg = "unknown error";
  do {
    if (!::IsWindow(hwnd)) {
      err_msg = "hwnd invalid";
      break;
    }
    auto process_window_info = GetProcessWindowInfo(hwnd);
    resp.window_class = process_window_info.window_class;
    resp.window_title = process_window_info.window_title;
    resp.exe_path = process_window_info.exe_path;
    if (!QFileInfo(resp.exe_path).isFile()) {
      err_msg = QString("exe not exist");
      break;
    }

    QString hook_dll_path = QApplication::applicationDirPath() + QDir::separator() + "x_plat_lib_name_hook.dll";
    if (!QFileInfo(hook_dll_path).isFile()) {
      err_msg = QString("hook dll not exist");
      break;
    }
    DWORD process_id = 0;
    GetWindowThreadProcessId(hwnd, &process_id);
    if (!X_PLAT_LIB_NAME_BASE::HookUtil::InjectDll(process_id, hook_dll_path.toStdString())) {
      LOG_WARN() << "inject dll failed: (pid: " << process_id << ", dll_path: " << hook_dll_path.toStdString() << ").";
      err_msg = QString("inject dll failed");
      break;
    }

    err_msg = "";
    result = true;
  } while (false);
  resp.result = result;
  resp.err_msg = err_msg;

  return resp;
}

#endif
