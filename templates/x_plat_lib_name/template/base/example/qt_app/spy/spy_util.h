#pragma once

#include <QString>

//
#if defined(Q_OS_WINDOWS)
#include <Windows.h>
#endif

//
#include "x_plat_lib_name_qt_common/json/qjson.h"

#if defined(Q_OS_WINDOWS)
struct BaseProcessWindowInfo {
  QString window_title;
  QString window_class;
  QString exe_path;
};

struct ProcessWindowInfo : public BaseProcessWindowInfo {
  QT_AUTO_SAFE_JSON_CONVERTER(ProcessWindowInfo, window_title, window_class, exe_path);
};

ProcessWindowInfo GetProcessWindowInfo(HWND hwnd);

struct ProcessWindowHookInfo : public BaseProcessWindowInfo {
  bool result;
  QString err_msg;

  QT_AUTO_SAFE_JSON_CONVERTER(ProcessWindowHookInfo, result, err_msg, window_title, window_class, exe_path);
};
ProcessWindowHookInfo InjectDll(HWND hwnd);
#endif
