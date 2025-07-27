#include "temp_files.h"

//
#include "7z_detail/cpp/windows/file_dir.h"

using namespace NWindows;
using namespace NFile;

void CTempFiles::Clear() {
  while (!Paths.IsEmpty()) {
    if (NeedDeleteFiles) NDir::DeleteFileAlways(Paths.Back());
    Paths.DeleteBack();
  }
}
