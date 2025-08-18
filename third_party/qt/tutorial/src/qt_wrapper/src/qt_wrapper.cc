#include "qt_wrapper/qt_wrapper.h"

// stl
#include <atomic>
#include <cstdint>
#include <mutex>

//
#include "spdlog_wrapper/log/logger.h"

BEGIN_NAMESPACE_QT_WRAPPER

QT_WRAPPER_API const char* GetVersion() { return "1.0.0.0"; }

END_NAMESPACE_QT_WRAPPER
