#pragma once

#include <string>

class XPlatLibNameCoreApplication {
 public:
  static void Quit();
  static bool OpenFolder(const std::string& folder_path);
};
