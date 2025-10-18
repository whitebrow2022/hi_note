#include "screen_win.h"

// windows headers
#include <Windows.h>

#ifndef DPI_ENUMS_DECLARED
typedef enum {
  PROCESS_DPI_UNAWARE = 0,
  PROCESS_SYSTEM_DPI_AWARE = 1,
  PROCESS_PER_MONITOR_DPI_AWARE = 2
} PROCESS_DPI_AWARENESS;
typedef enum {
  MDT_EFFECTIVE_DPI = 0,
  MDT_ANGULAR_DPI = 1,
  MDT_RAW_DPI = 2,
  MDT_DEFAULT = MDT_EFFECTIVE_DPI
} MONITOR_DPI_TYPE;
#endif

typedef HRESULT(WINAPI* PFN_GetDpiForMonitor)(HMONITOR, MONITOR_DPI_TYPE, UINT*,
                                              UINT*);  // Shcore.lib + dll, Windows 8.1+

namespace {
BOOL IsWindowsVersionOrGreater(WORD major, WORD minor, WORD) {
  typedef LONG(WINAPI * PFN_RtlVerifyVersionInfo)(OSVERSIONINFOEXW*, ULONG, ULONGLONG);
  static PFN_RtlVerifyVersionInfo RtlVerifyVersionInfoFn = nullptr;
  if (RtlVerifyVersionInfoFn == nullptr)
    if (HMODULE ntdllModule = ::GetModuleHandleA("ntdll.dll"))
      RtlVerifyVersionInfoFn = (PFN_RtlVerifyVersionInfo)GetProcAddress(ntdllModule, "RtlVerifyVersionInfo");
  if (RtlVerifyVersionInfoFn == nullptr) return FALSE;

  RTL_OSVERSIONINFOEXW versionInfo = {};
  ULONGLONG conditionMask = 0;
  versionInfo.dwOSVersionInfoSize = sizeof(RTL_OSVERSIONINFOEXW);
  versionInfo.dwMajorVersion = major;
  versionInfo.dwMinorVersion = minor;
  VER_SET_CONDITION(conditionMask, VER_MAJORVERSION, VER_GREATER_EQUAL);
  VER_SET_CONDITION(conditionMask, VER_MINORVERSION, VER_GREATER_EQUAL);
  return (RtlVerifyVersionInfoFn(&versionInfo, VER_MAJORVERSION | VER_MINORVERSION, conditionMask) == 0) ? TRUE : FALSE;
}

float Win32GetDpiScaleForMonitor(void* monitor) {
  UINT xdpi = 96, ydpi = 96;
  if (IsWindowsVersionOrGreater(HIBYTE(0x0603), LOBYTE(0x0603), 0)) {
    static HINSTANCE shcore_dll = ::LoadLibraryA("shcore.dll");  // Reference counted per-process
    static PFN_GetDpiForMonitor GetDpiForMonitorFn = nullptr;
    if (GetDpiForMonitorFn == nullptr && shcore_dll != nullptr)
      GetDpiForMonitorFn = (PFN_GetDpiForMonitor)::GetProcAddress(shcore_dll, "GetDpiForMonitor");
    if (GetDpiForMonitorFn != nullptr) {
      GetDpiForMonitorFn((HMONITOR)monitor, MDT_EFFECTIVE_DPI, &xdpi, &ydpi);
      // IM_ASSERT(xdpi == ydpi);  // Please contact me if you hit this assert!
      return xdpi / 96.0f;
    }
  }
#ifndef NOGDI
  const HDC dc = ::GetDC(nullptr);
  xdpi = ::GetDeviceCaps(dc, LOGPIXELSX);
  ydpi = ::GetDeviceCaps(dc, LOGPIXELSY);
  // IM_ASSERT(xdpi == ydpi);  // Please contact me if you hit this assert!
  ::ReleaseDC(nullptr, dc);
#endif
  return xdpi / 96.0f;
}
}  // namespace

BEGIN_NAMESPACE_X_PLAT_LIB_NAME_BASE

float ScreenWin::GetDpiScaleForMonitor(void* monitor) { return Win32GetDpiScaleForMonitor(monitor); }

float ScreenWin::GetDpiScaleForPrimaryMonitor() {
  // HMONITOR monitor = MonitorFromWindow(nullptr, MONITOR_DEFAULTTOPRIMARY);
  HMONITOR monitor = MonitorFromPoint(POINT{0, 0}, MONITOR_DEFAULTTOPRIMARY);
  return GetDpiScaleForMonitor(monitor);
}

END_NAMESPACE_X_PLAT_LIB_NAME_BASE
