#pragma once

#if defined(WIN_UIKIT_COMPONENT_BUILD)
#if defined(WIN32)

#if defined(WIN_UIKIT_IMPLEMENTATION)
#define WIN_UIKIT_EXPORT __declspec(dllexport)
#else
#define WIN_UIKIT_EXPORT __declspec(dllimport)
#endif  // defined(WIN_UIKIT_IMPLEMENTATION)

#else  // defined(WIN32)
#if defined(WIN_UIKIT_IMPLEMENTATION)
#define WIN_UIKIT_EXPORT __attribute__((visibility("default")))
#else
#define WIN_UIKIT_EXPORT
#endif  // defined(WIN_UIKIT_IMPLEMENTATION)
#endif

#else  // defined(WIN_UIKIT_COMPONENT_BUILD)
#define WIN_UIKIT_EXPORT
#endif

#define WIN_UIKIT_API WIN_UIKIT_EXPORT

#define BEGIN_NAMESPACE_WIN_UIKIT namespace win_uikit {
#define END_NAMESPACE_WIN_UIKIT }
#define WIN_UIKIT win_uikit
