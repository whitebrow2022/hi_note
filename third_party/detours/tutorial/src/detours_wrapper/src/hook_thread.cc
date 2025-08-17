#include "hook_thread.h"

//
#include <Windows.h>

//
#include "detours.h"

//
#include "spdlog_wrapper/log/logger.h"

using CreateThread_Func = HANDLE(WINAPI*)(_In_opt_ LPSECURITY_ATTRIBUTES lpThreadAttributes, _In_ SIZE_T dwStackSize,
                                          _In_ LPTHREAD_START_ROUTINE lpStartAddress,
                                          _In_opt_ __drv_aliasesMem LPVOID lpParameter, _In_ DWORD dwCreationFlags,
                                          _Out_opt_ LPDWORD lpThreadId);

namespace {
bool thread_hook_inited = false;

CreateThread_Func OriginalCreateThread = nullptr;

HANDLE WINAPI HookCreateThread(_In_opt_ LPSECURITY_ATTRIBUTES lpThreadAttributes, _In_ SIZE_T dwStackSize,
                               _In_ LPTHREAD_START_ROUTINE lpStartAddress, _In_opt_ __drv_aliasesMem LPVOID lpParameter,
                               _In_ DWORD dwCreationFlags, _Out_opt_ LPDWORD lpThreadId) {
  LOG_TRACE() << "begin:";
  HANDLE handle =
      OriginalCreateThread(lpThreadAttributes, dwStackSize, lpStartAddress, lpParameter, dwCreationFlags, lpThreadId);
  LOG_TRACE() << "end.";
  return handle;
}
}  // namespace

void InitThreadHook() {
  LOG_TRACE() << "";
  if (thread_hook_inited) {
    return;
  }
  HMODULE kernel_handle = GetModuleHandleW(L"kernel32.dll");
  if (!kernel_handle) {
    return;
  }
  thread_hook_inited = true;

  OriginalCreateThread = reinterpret_cast<CreateThread_Func>(GetProcAddress(kernel_handle, "CreateThread"));
  if (OriginalCreateThread) {
    DetourAttach(&(PVOID&)OriginalCreateThread, HookCreateThread);
  }
}
void UninitThreadHook() {
  LOG_TRACE() << "";
  if (!thread_hook_inited) {
    return;
  }
  thread_hook_inited = false;
  if (OriginalCreateThread) {
    DetourDetach(&(PVOID&)OriginalCreateThread, HookCreateThread);
    OriginalCreateThread = nullptr;
  }
}
