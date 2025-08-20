#pragma once

#include <Windows.h>

#define USE_MSG_THREAD 1

#define WIN_MSG_TEST_SEND_MSG WM_USER + 1
#define WIN_MSG_TEST_POST_MSG WM_USER + 2

HWND GetThreadWndHandel();
