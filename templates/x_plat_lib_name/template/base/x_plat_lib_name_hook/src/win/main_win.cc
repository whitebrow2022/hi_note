#include <windows.h>

//
#include "hook_win.h"

BOOL APIENTRY DllMain(HMODULE hModule, DWORD ulReasonForCall, LPVOID /*lpReserved*/) {
  if (ulReasonForCall == DLL_PROCESS_ATTACH) {
    DisableThreadLibraryCalls(hModule);

    HookApi();
  } else if (ulReasonForCall == DLL_PROCESS_DETACH) {
    UnHookApi();
  }
  return TRUE;
}
