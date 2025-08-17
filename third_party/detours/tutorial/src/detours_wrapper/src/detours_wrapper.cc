#include "detours_wrapper/detours_wrapper.h"

// for detours
#include <Windows.h>

// stl
#include <iostream>
#include <string>

//
#include "detours.h"

//
#include "hook_thread.h"

BEGIN_NAMESPACE_DETOURS_WRAPPER

DETOURS_WRAPPER_API const char* GetVersion() { return "1.0.0.0"; }

namespace {
bool hook_inited = false;
}

DETOURS_WRAPPER_API void InitHook() {
  if (hook_inited) {
    return;
  }
  hook_inited = true;

  DetourTransactionBegin();
  DetourUpdateThread(GetCurrentThread());
  {
    InitThreadHook();
  }
  DetourTransactionCommit();
}
DETOURS_WRAPPER_API void UninitHook() {
  if (!hook_inited) {
    return;
  }
  hook_inited = false;

  DetourTransactionBegin();
  DetourUpdateThread(GetCurrentThread());
  {
    UninitThreadHook();
  }
  DetourTransactionCommit();
}

END_NAMESPACE_DETOURS_WRAPPER
