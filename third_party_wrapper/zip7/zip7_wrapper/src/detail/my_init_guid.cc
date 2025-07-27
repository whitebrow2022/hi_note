#include "7z_detail/cpp/common/my_init_guid.h"

#include <string>
#include <vector>

#include "7z_detail/cpp/common/my_windows.h"

#ifdef _WIN32

#ifndef Z7_OLD_WIN_SDK

#if defined(__MINGW32__) || defined(__MINGW64__)
#include <psapi.h>
#else
#include <Psapi.h>
#endif

#else  // Z7_OLD_WIN_SDK

typedef struct {
  DWORD cb;
  DWORD PageFaultCount;
  SIZE_T PeakWorkingSetSize;
  SIZE_T WorkingSetSize;
  SIZE_T QuotaPeakPagedPoolUsage;
  SIZE_T QuotaPagedPoolUsage;
  SIZE_T QuotaPeakNonPagedPoolUsage;
  SIZE_T QuotaNonPagedPoolUsage;
  SIZE_T PagefileUsage;
  SIZE_T PeakPagefileUsage;
} PROCESS_MEMORY_COUNTERS;
typedef PROCESS_MEMORY_COUNTERS *PPROCESS_MEMORY_COUNTERS;

#endif  // Z7_OLD_WIN_SDK

#else  // _WIN32
#include <sys/ioctl.h>
#include <sys/time.h>
#include <sys/times.h>
#include <unistd.h>
#endif  // _WIN32

//
#include "7z_detail/c/cpu_arch.h"

//
#include "7z_detail/cpp/common/command_line_parser.h"
#include "7z_detail/cpp/common/int_to_string.h"
#include "7z_detail/cpp/common/my_exception.h"
#include "7z_detail/cpp/common/string_convert.h"
#include "7z_detail/cpp/common/string_to_int.h"
#include "7z_detail/cpp/common/utf_convert.h"

//
#include "7z_detail/cpp/windows/error_msg.h"
#include "7z_detail/cpp/windows/file_dir.h"
#include "7z_detail/cpp/windows/time_utils.h"

//
#include "7z_detail/cpp/7zip/ui/common/archive_command_line.h"
#include "7z_detail/cpp/7zip/ui/common/exit_code.h"

#ifdef Z7_EXTERNAL_CODECS
#include "7z_detail/cpp/7zip/ui/common/load_codecs.h"
#endif

//
#include "7z_detail/cpp/7zip/common/register_codec.h"

//

#ifdef Z7_PROG_VARIANT_R
#include "7z_detail/c/7z_version.h"
#else
#include "7z_detail/cpp/7zip/my_version.h"
#endif

#ifdef Z7_EXTERNAL_CODECS
extern const CExternalCodecs *g_ExternalCodecs_Ptr;
const CExternalCodecs *g_ExternalCodecs_Ptr = nullptr;
#endif
