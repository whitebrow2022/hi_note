#include "hook_util_win.h"

// win headers
#include <Windows.h>
// win other headers
#include <Psapi.h>
#include <Tlhelp32.h>
#include <winternl.h>

// std
#include <list>
#include <string>

// base
#include "x_plat_lib_name_base/log/logger.h"
#include "x_plat_lib_name_base/string/string_util.h"

namespace {
bool InjectWinDll(DWORD processId, const wchar_t* dllPath) {
  HANDLE hProcess = OpenProcess(PROCESS_ALL_ACCESS, FALSE, processId);
  if (!hProcess) {
    LOG_WARN() << "Failed to open target process. Error: " << GetLastError();
    return false;
  }

  void* pRemoteMemory = VirtualAllocEx(hProcess, nullptr, wcslen(dllPath) * sizeof(wchar_t) + 1,
                                       MEM_COMMIT | MEM_RESERVE, PAGE_READWRITE);
  if (!pRemoteMemory) {
    LOG_WARN() << "Failed to allocate memory in target process. Error: " << GetLastError();
    CloseHandle(hProcess);
    return false;
  }

  if (!WriteProcessMemory(hProcess, pRemoteMemory, dllPath, wcslen(dllPath) * sizeof(wchar_t) + 1, nullptr)) {
    LOG_WARN() << "Failed to write DLL path to target process memory. Error: " << GetLastError();
    VirtualFreeEx(hProcess, pRemoteMemory, 0, MEM_RELEASE);
    CloseHandle(hProcess);
    return false;
  }

  HMODULE hmodule = GetModuleHandleW(L"kernel32.dll");
  if (!hmodule) {
    LOG_WARN() << "Failed to GetModuleHandle. Error: " << GetLastError();
    VirtualFreeEx(hProcess, pRemoteMemory, 0, MEM_RELEASE);
    CloseHandle(hProcess);
    return false;
  }

  LPVOID pLoadLibrary = GetProcAddress(hmodule, "LoadLibraryW");
  if (!pLoadLibrary) {
    LOG_WARN() << "Failed to get LoadLibrary address. Error: " << GetLastError();
    VirtualFreeEx(hProcess, pRemoteMemory, 0, MEM_RELEASE);
    CloseHandle(hProcess);
    return false;
  }

  HANDLE hRemoteThread =
      CreateRemoteThread(hProcess, nullptr, 0, (LPTHREAD_START_ROUTINE)pLoadLibrary, pRemoteMemory, 0, nullptr);
  if (!hRemoteThread) {
    LOG_WARN() << "Failed to create remote thread. Error: " << GetLastError();
    VirtualFreeEx(hProcess, pRemoteMemory, 0, MEM_RELEASE);
    CloseHandle(hProcess);
    return false;
  }

  WaitForSingleObject(hRemoteThread, INFINITE);

  VirtualFreeEx(hProcess, pRemoteMemory, 0, MEM_RELEASE);
  CloseHandle(hRemoteThread);
  CloseHandle(hProcess);

  return true;
}
}  // namespace

BEGIN_NAMESPACE_X_PLAT_LIB_NAME_BASE

bool HookUtilWin::InjectDll(uint32_t process_id, const std::string& dll_path) {
  LOG_TRACE() << "process id: " << process_id << "; dll path: " << dll_path;
  std::wstring dll_wpath = StringUtil::Utf8ToUtf16(dll_path);
  return InjectWinDll(process_id, dll_wpath.c_str());
}

END_NAMESPACE_X_PLAT_LIB_NAME_BASE
