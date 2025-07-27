#pragma once

#include "7z_detail/cpp/common/my_string.h"
#include "7z_detail/cpp/common/my_types.h"

namespace NWindows {
namespace NFile {
namespace NSystem {

#ifdef _WIN32

bool MyGetVolumeInformation(CFSTR rootPath, UString &volumeName, LPDWORD volumeSerialNumber,
                            LPDWORD maximumComponentLength, LPDWORD fileSystemFlags, UString &fileSystemName);

UINT MyGetDriveType(CFSTR pathName);

bool MyGetDiskFreeSpace(CFSTR rootPath, UInt64 &clusterSize, UInt64 &totalSize, UInt64 &freeSize);

#endif

}  // namespace NSystem
}  // namespace NFile
}  // namespace NWindows
