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
  wss << L"[FindProc]" << wstr;
  OutputDebugStringW(wss.str().c_str());
}
}  // namespace

namespace {
std::list<int> GetRunningProcessIdList(const std::wstring& process_name) {
  std::list<int> ids;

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

int FindProcByName(const TCHAR* process_name_wchars) {
  // Created: 12/29/2000  (RK)
  // Last modified: 6/16/2003  (RK)
  // Please report any problems or bugs to kochhar@physiology.wisc.edu
  // The latest version of this routine can be found at:
  //     http://www.neurophys.wisc.edu/ravi/software/killproc/
  // Check whether the process "szToFind" is currently running in memory
  // This works for Win/95/98/ME and also Win/NT/2000/XP
  // The process name is case-insensitive, i.e. "notepad.exe" and "NOTEPAD.EXE"
  // will both work (for szToFind)
  // Return codes are as follows:
  //   0   = Process was not found
  //   1   = Process was found
  //   605 = Unable to search for process
  //   606 = Unable to identify system type
  //   607 = Unsupported OS
  //   632 = Process name is invalid
  // Change history:
  //  3/10/2002   - Fixed memory leak in some cases (hSnapShot and
  //                and hSnapShotm were not being closed sometimes)
  //  6/13/2003   - Removed iFound (was not being used, as pointed out
  //                by John Emmas)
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
    std::wstringstream wss;
    wss << L" found: " << process_name_wchars << L", count: " << finded_list.size();
    LogMessage(wss.str());
  }
  return 1;
}
