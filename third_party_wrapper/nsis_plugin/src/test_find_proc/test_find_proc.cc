#include <iostream>

#include "find_proc_impl.h"

int main(int /*argc*/, char* /*argv*/[]) {
  do {
    FindProcByName(TEXT("qt_app.exe"));
  } while (false);
  return 0;
}
