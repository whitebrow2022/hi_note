#include "process_util_win.h"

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

using NtQueryInformationProcessFunc = NTSTATUS(NTAPI*)(HANDLE ProcessHandle, PROCESSINFOCLASS ProcessInformationClass,
                                                       PVOID ProcessInformation, ULONG ProcessInformationLength,
                                                       PULONG ReturnLength);
namespace {

std::wstring GetProcessCmdLineFromProcessId(DWORD process_id) {
  std::wstring cmd_line;

  HANDLE process_handle = OpenProcess(PROCESS_QUERY_INFORMATION | PROCESS_VM_READ, FALSE, process_id);
  if (!process_handle) {
    return cmd_line;
  }
  do {
    static NtQueryInformationProcessFunc nt_query_information_process = nullptr;
    if (!nt_query_information_process) {
      HMODULE ntdll_module = GetModuleHandleW(L"ntdll.dll");
      if (!ntdll_module) {
        break;
      }
      nt_query_information_process =
          reinterpret_cast<NtQueryInformationProcessFunc>(GetProcAddress(ntdll_module, "NtQueryInformationProcess"));
    }

    if (!nt_query_information_process) {
      break;
    }

    PROCESS_BASIC_INFORMATION pbi{};
    ULONG return_length = 0;
    NTSTATUS status =
        nt_query_information_process(process_handle, ProcessBasicInformation, &pbi, sizeof(pbi), &return_length);
    if (!NT_SUCCESS(status)) {
      break;
    }
    PEB peb;
    if (!ReadProcessMemory(process_handle, pbi.PebBaseAddress, &peb, sizeof(peb), NULL)) {
      DWORD err_code = ::GetLastError();
      LOG_ERROR() << "ReadProcessMemory error code: " << err_code;
      break;
    }
    RTL_USER_PROCESS_PARAMETERS upp;
    if (!ReadProcessMemory(process_handle, peb.ProcessParameters, &upp, sizeof(upp), NULL)) {
      break;
    }

    cmd_line = std::wstring(upp.CommandLine.Length / sizeof(WCHAR), L'\0');
    if (!ReadProcessMemory(process_handle, upp.CommandLine.Buffer, cmd_line.data(), upp.CommandLine.Length, NULL)) {
      break;
    }
  } while (false);
  if (process_handle) {
    CloseHandle(process_handle);
  }
  return cmd_line;
}

std::list<DWORD> GetProcessIdByCmdLine(const std::wstring& req_process_path, const std::wstring& req_cmd_line) {
  std::list<DWORD> ids;
  HANDLE snapshot = ::CreateToolhelp32Snapshot(TH32CS_SNAPPROCESS, 0);
  if (NULL != snapshot && INVALID_HANDLE_VALUE != snapshot) {
    PROCESSENTRY32W entry;
    entry.dwSize = sizeof(entry);

    // enumerate processes
    if (::Process32FirstW(snapshot, &entry)) {
      do {
        // compare process name
        ids.push_back(entry.th32ProcessID);
      } while (::Process32NextW(snapshot, &entry));
    }

    // clean resource
    ::CloseHandle(snapshot);
  }

  std::list<DWORD> ret_ids;
  for (auto it = ids.begin(); it != ids.end(); ++it) {
    constexpr const int kProcessPathBufferLength = 2028;
    std::wstring process_path;
    std::wstring process_cmd_line;
    DWORD process_id = *it;
    HANDLE process_handle = ::OpenProcess(PROCESS_QUERY_INFORMATION, FALSE, process_id);
    if (process_handle != NULL && process_handle != INVALID_HANDLE_VALUE) {
      WCHAR buffer[kProcessPathBufferLength] = {0};
      ::GetModuleFileNameExW(process_handle, NULL, buffer, MAX_PATH);
      process_path = buffer;
      ::CloseHandle(process_handle);

      process_cmd_line = GetProcessCmdLineFromProcessId(process_id);

      if (req_process_path == process_path && req_cmd_line == process_cmd_line) {
        ret_ids.push_back(process_id);
      }
    }
  }

  return ret_ids;
}

}  // namespace

BEGIN_NAMESPACE_X_PLAT_LIB_NAME_BASE

std::vector<ProcessUtil::ProcessInfo> ProcessUtilWin::CollectRunningProcessInfo() {
  std::vector<ProcessUtil::ProcessInfo> running_process_info_arr;

  std::list<DWORD> ids;
  HANDLE snapshot = ::CreateToolhelp32Snapshot(TH32CS_SNAPPROCESS, 0);
  if (NULL != snapshot && INVALID_HANDLE_VALUE != snapshot) {
    PROCESSENTRY32W entry;
    entry.dwSize = sizeof(entry);

    // enumerate processes
    if (::Process32FirstW(snapshot, &entry)) {
      do {
        // compare process name
        ids.push_back(entry.th32ProcessID);
      } while (::Process32NextW(snapshot, &entry));
    }

    // clean resource
    ::CloseHandle(snapshot);
  }

  for (auto it = ids.begin(); it != ids.end(); ++it) {
    constexpr const int kProcessPathBufferLength = 2028;
    std::wstring process_path;
    std::wstring process_cmd_line;
    DWORD process_id = *it;
    HANDLE process_handle = ::OpenProcess(PROCESS_QUERY_INFORMATION, FALSE, process_id);
    if (process_handle != NULL && process_handle != INVALID_HANDLE_VALUE) {
      WCHAR buffer[kProcessPathBufferLength] = {0};
      ::GetModuleFileNameExW(process_handle, NULL, buffer, MAX_PATH);
      process_path = buffer;
      ::CloseHandle(process_handle);

      process_cmd_line = GetProcessCmdLineFromProcessId(process_id);

      ProcessUtil::ProcessInfo info;
      info.process_path = StringUtil::Utf16ToUtf8(process_path);
      info.process_cmdline = StringUtil::Utf16ToUtf8(process_cmd_line);
      running_process_info_arr.push_back(info);
    }
  }

  return running_process_info_arr;
}

END_NAMESPACE_X_PLAT_LIB_NAME_BASE
