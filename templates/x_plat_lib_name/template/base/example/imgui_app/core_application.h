#pragma once

#include <string>

class CoreApplication {
 public:
  static void Quit();
  static bool OpenFolder(const std::string& folder_path);
};
