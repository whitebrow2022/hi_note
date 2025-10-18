#include "hook_win.h"

//
#include <Windows.h>

//
#include "detours.h"

using CreateProcessW_Func = BOOL(WINAPI*)(_In_opt_ LPCWSTR lpApplicationName, _Inout_opt_ LPWSTR lpCommandLine,
                                          _In_opt_ LPSECURITY_ATTRIBUTES lpProcessAttributes,
                                          _In_opt_ LPSECURITY_ATTRIBUTES lpThreadAttributes, _In_ BOOL bInheritHandles,
                                          _In_ DWORD dwCreationFlags, _In_opt_ LPVOID lpEnvironment,
                                          _In_opt_ LPCWSTR lpCurrentDirectory, _In_ LPSTARTUPINFOW lpStartupInfo,
                                          _Out_ LPPROCESS_INFORMATION lpProcessInformation);

namespace {
CreateProcessW_Func OriginalCreateProcessW = nullptr;
bool hook_inited = false;

BOOL WINAPI HookCreateProcessW(_In_opt_ LPCWSTR lpApplicationName, _Inout_opt_ LPWSTR lpCommandLine,
                               _In_opt_ LPSECURITY_ATTRIBUTES lpProcessAttributes,
                               _In_opt_ LPSECURITY_ATTRIBUTES lpThreadAttributes, _In_ BOOL bInheritHandles,
                               _In_ DWORD dwCreationFlags, _In_opt_ LPVOID lpEnvironment,
                               _In_opt_ LPCWSTR lpCurrentDirectory, _In_ LPSTARTUPINFOW lpStartupInfo,
                               _Out_ LPPROCESS_INFORMATION lpProcessInformation) {
  OutputDebugStringA("HookCreateProcessW enter");
  bool ret =
      OriginalCreateProcessW(lpApplicationName, lpCommandLine, lpProcessAttributes, lpThreadAttributes, bInheritHandles,
                             dwCreationFlags, lpEnvironment, lpCurrentDirectory, lpStartupInfo, lpProcessInformation);
  lpProcessInformation->hProcess = 0;
  OutputDebugStringA("HookCreateProcessW exit");
  return ret;
}
}  // namespace

void HookApi() {
  OutputDebugStringA("HookApi enter");
  if (hook_inited) {
    return;
  }
  HMODULE kernel_handle = GetModuleHandleW(L"kernel32.dll");
  if (!kernel_handle) {
    return;
  }
  hook_inited = true;

  DetourTransactionBegin();
  DetourUpdateThread(GetCurrentThread());
  {
    OriginalCreateProcessW = reinterpret_cast<CreateProcessW_Func>(GetProcAddress(kernel_handle, "CreateProcessW"));
    if (OriginalCreateProcessW) {
      DetourAttach(&(PVOID&)OriginalCreateProcessW, HookCreateProcessW);
    }
  }
  DetourTransactionCommit();
  OutputDebugStringA("HookApi exit");
}

void UnHookApi() {
  OutputDebugStringA("UnHookApi enter");
  if (!hook_inited) {
    return;
  }
  hook_inited = false;

  DetourTransactionBegin();
  DetourUpdateThread(GetCurrentThread());
  {
    DetourDetach(&(PVOID&)OriginalCreateProcessW, HookCreateProcessW);
  }
  DetourTransactionCommit();
  OutputDebugStringA("UnHookApi exit");
}
