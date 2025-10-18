#include <Windows.h>

//
#include <Shlwapi.h>
#include <psapi.h>
#include <tchar.h>
#include <tlhelp32.h>

//
#include <list>
#include <sstream>
#include <string>

namespace {
void LogMessage(const std::wstring& wstr) {
  std::wstringstream wss;
  wss << L"[KillProc]" << wstr;
  OutputDebugStringW(wss.str().c_str());
}
}  // namespace

namespace {
std::list<DWORD> GetRunningProcessIdList(const std::wstring& process_name) {
  std::list<DWORD> ids;

  if (process_name.empty()) {
    return ids;
  }

  HANDLE snapshot = ::CreateToolhelp32Snapshot(TH32CS_SNAPPROCESS, 0);
  if (NULL != snapshot && INVALID_HANDLE_VALUE != snapshot) {
    PROCESSENTRY32W entry;
    entry.dwSize = sizeof(entry);

    // enumerate processes
    if (::Process32FirstW(snapshot, &entry)) {
      do {
        // compare process name
        if (0 == wcsicmp(entry.szExeFile, process_name.c_str())) {
          // found, accumulate count
          ids.push_back(entry.th32ProcessID);
        }
#if 0
        {
          std::wstringstream wss;
          wss << L" curr process: " << entry.szExeFile;
          LogMessage(wss.str());
        }
#endif
      } while (::Process32NextW(snapshot, &entry));
    }

    // clean resource
    ::CloseHandle(snapshot);
  }

  return ids;
}
}  // namespace

int KillProcByName(const TCHAR* process_name_wchars) {
  // Created: 6/23/2000  (RK)
  // Last modified: 3/10/2002  (RK)
  // Please report any problems or bugs to kochhar@physiology.wisc.edu
  // The latest version of this routine can be found at:
  //     http://www.neurophys.wisc.edu/ravi/software/killproc/
  // Terminate the process "szToTerminate" if it is currently running
  // This works for Win/95/98/ME and also Win/NT/2000/XP
  // The process name is case-insensitive, i.e. "notepad.exe" and "NOTEPAD.EXE"
  // will both work (for szToTerminate)
  // Return codes are as follows:
  //   0   = Process was successfully terminated
  //   603 = Process was not currently running
  //   604 = No permission to terminate process
  //   605 = Unable to load PSAPI.DLL
  //   602 = Unable to terminate process for some other reason
  //   606 = Unable to identify system type
  //   607 = Unsupported OS
  //   632 = Invalid process name
  //   700 = Unable to get procedure address from PSAPI.DLL
  //   701 = Unable to get process list, EnumProcesses failed
  //   702 = Unable to load KERNEL32.DLL
  //   703 = Unable to get procedure address from KERNEL32.DLL
  //   704 = CreateToolhelp32Snapshot failed
  // Change history:
  //   modified 3/8/2002  - Borland-C compatible if BORLANDC is defined as
  //                        suggested by Bob Christensen
  //   modified 3/10/2002 - Removed memory leaks as suggested by
  //                        Jonathan Richard-Brochu (handles to Proc and Snapshot
  //                        were not getting closed properly in some cases)
  if (!process_name_wchars) {
    LogMessage(L"empty process name");
    return 0;
  } else {
    std::wstringstream wss;
    wss << L" to find process: " << process_name_wchars;
    LogMessage(wss.str());
  }

  std::wstring to_find_process_name(process_name_wchars);
  auto finded_list = GetRunningProcessIdList(to_find_process_name);
  if (finded_list.empty()) {
    std::wstringstream wss;
    wss << L" not found: " << process_name_wchars;
    LogMessage(wss.str());
    return 0;
  } else {
    {
      std::wstringstream wss;
      wss << L" found: " << process_name_wchars << L", count: " << finded_list.size();
      LogMessage(wss.str());
    }
    for (auto process_id : finded_list) {
      auto process_handle = OpenProcess(PROCESS_TERMINATE, FALSE, process_id);
      if (process_handle) {
        if (TerminateProcess(process_handle, 0)) {
          CloseHandle(process_handle);
        } else {
          std::wstringstream wss;
          wss << L" close " << process_name_wchars << L" failed: " << GetLastError();
          LogMessage(wss.str());
          CloseHandle(process_handle);
          return 602;
        }
      }
    }
  }
  return 0;
}
