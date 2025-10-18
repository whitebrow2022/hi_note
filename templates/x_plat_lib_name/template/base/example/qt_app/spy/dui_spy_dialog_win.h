#pragma once

#include "x_plat_lib_name_win_uikit/dui_window_finder.h"

//
#include <QString>

class DuiSpyDialog : public X_PLAT_LIB_NAME_WIN_UIKIT::DuiWindowFinder {
 public:
  DuiSpyDialog();
  ~DuiSpyDialog();

 protected:
  void OnFoundWindowAccepted() override;
  void OnWindowFinding() override;
  void OnWindowFound() override;
};
