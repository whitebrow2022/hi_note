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
#include "core/find_proc_impl.h"

HINSTANCE g_hInstance;
HWND g_hwndParent;

BOOL WINAPI _DllMainCRTStartup(HANDLE hInst, ULONG /*ul_reason_for_call*/, LPVOID /*lpReserved*/) {
  g_hInstance = (struct HINSTANCE__*)hInst;
  return TRUE;
}

//
// This is the only exported function, FindProc. It receives the name
// of a process through the NSIS stack. The return-value from the
// FindProcByName function is stored in the $R0 variable, so push
// it before calling FindProc function if you don't want to lose the
// data that R0 could contain.
//
// You can call this function in NSIS like this:
//
// FindProcDLL::FindProc "process_name.exe"
//
// example:
//    FindProcDLL::FindProc "msnmsgr.exe"
//  would return 1 in R0 if running
//  if it's not running, it would return 0.
//
//  ---------------------------      ----     ---    --   -

extern "C" __declspec(dllexport) void FindProc(HWND hwndParent, int string_size, TCHAR* variables, stack_t** stacktop) {
  TCHAR parameter[200];
  int value;
  g_hwndParent = hwndParent;
  EXDLL_INIT();
  {
    popstring(parameter);
    value = FindProcByName(parameter);
    _stprintf(parameter, _T("%d"), value);
    setuservariable(INST_R0, parameter);
  }
}
