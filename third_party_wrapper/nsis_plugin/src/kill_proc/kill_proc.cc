#include <Windows.h>

//
#include <tchar.h>
#include <tlhelp32.h>

//
#include <sstream>
#include <string>

//
#include "exdll.h"

//
#include "core/kill_proc_impl.h"

HINSTANCE g_hInstance;
HWND g_hwndParent;

BOOL WINAPI _DllMainCRTStartup(HANDLE hInst, ULONG /*ul_reason_for_call*/, LPVOID /*lpReserved*/) {
  g_hInstance = (struct HINSTANCE__*)hInst;
  return TRUE;
}

//
// This is the only exported function, KillProc. It receives the name
// of a process through the NSIS stack. The return-value from the
// KILL_PROC_BY_NAME function is stored in the $R0 variable, so push
// it before calling KillProc function if you don't want to lose the
// data that R0 could contain.
//
// You can call this function in NSIS like this:
//
// KillProcDLL::KillProc "process_name.exe"
//
// example:
//    KillProcDLL::KillProc "msnmsgr.exe"
//  would close MSN Messenger if running, and return 0 in R0
//  if it's not running, it would return 603.
//
//  ---------------------------      ----     ---    --   -

extern "C" __declspec(dllexport) void KillProc(HWND hwndParent, int string_size, TCHAR* variables, stack_t** stacktop) {
  TCHAR parameter[200];
  TCHAR temp[10];
  int value;
  g_hwndParent = hwndParent;
  EXDLL_INIT();
  {
    popstring(parameter);
    value = KillProcByName(parameter);
    _stprintf(parameter, _T("%d"), value);
    setuservariable(INST_R0, _itot(value, temp, 10));
  }
}
