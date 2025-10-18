#pragma once

#include <string>

class CXPlatLibNameApp : public CWinApp {
 public:
  CXPlatLibNameApp();

  // Overrides
 public:
  BOOL InitInstance() override;

  // Implementation

  DECLARE_MESSAGE_MAP()
};

extern CXPlatLibNameApp the_app;
