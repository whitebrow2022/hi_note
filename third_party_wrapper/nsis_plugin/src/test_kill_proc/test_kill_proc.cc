#include <iostream>

#include "kill_proc_impl.h"

int main(int /*argc*/, char* /*argv*/[]) {
  do {
    KillProcByName(TEXT("qt_app.exe"));
  } while (false);
  return 0;
}
