#pragma once

#if defined(QT_WRAPPER_COMPONENT_BUILD)
#if defined(WIN32)

#if defined(QT_WRAPPER_IMPLEMENTATION)
#define QT_WRAPPER_EXPORT __declspec(dllexport)
#else
#define QT_WRAPPER_EXPORT __declspec(dllimport)
#endif  // defined(QT_WRAPPER_IMPLEMENTATION)

#else  // defined(WIN32)
#if defined(QT_WRAPPER_IMPLEMENTATION)
#define QT_WRAPPER_EXPORT __attribute__((visibility("default")))
#else
#define QT_WRAPPER_EXPORT
#endif  // defined(QT_WRAPPER_IMPLEMENTATION)
#endif

#else  // defined(QT_WRAPPER_COMPONENT_BUILD)
#define QT_WRAPPER_EXPORT
#endif

#define QT_WRAPPER_API QT_WRAPPER_EXPORT

#define BEGIN_NAMESPACE_QT_WRAPPER namespace qt_wrapper {
#define END_NAMESPACE_QT_WRAPPER }
#define QT_WRAPPER qt_wrapper
