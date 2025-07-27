#pragma once

#include "zip7_wrapper/zip7_wrapper_export.h"

// std
#include <string>
#include <vector>

BEGIN_NAMESPACE_ZIP7_WRAPPER

enum Zip7LogLevel {
  kTraceLogLevel = 0,
  kDebugLogLevel,
  kInfoLogLevel,
  kWarnLogLevel,
  kErrorLogLevel,
  kCriticalLogLevel,
};

using Zip7LogHandlerFunc = void (*)(Zip7LogLevel log_level, const std::string& file_name, int32_t line,
                                    const std::string& func_name, const std::string& msg);

ZIP7_WRAPPER_API void InstallZip7LogHandler(Zip7LogHandlerFunc log_handler);

END_NAMESPACE_ZIP7_WRAPPER
