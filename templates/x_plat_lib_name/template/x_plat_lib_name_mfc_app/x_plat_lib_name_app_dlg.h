#pragma once

#include <string>

// CXPlatLibNameDlg dialog
class CXPlatLibNameDlg : public CDialogEx {
  // Construction
 public:
  explicit CXPlatLibNameDlg(CWnd* pParent = NULL);  // standard constructor

// Dialog Data
#ifdef AFX_DESIGN_TIME
  enum { IDD = IDD_X_PLAT_LIB_NAME_MFCAPP_DIALOG };
#endif

 protected:
  void DoDataExchange(CDataExchange* pDX) override;  // DDX/DDV support

  // Implementation
 protected:
  HICON hicon_{nullptr};
  CButton valid_file_select_btn_;
  CButton execute_btn_;
  CEdit valid_file_selete_edit_;
  std::wstring file_selete_path_;
  std::wstring file_selete_folder_;

  // Generated message map functions
  BOOL OnInitDialog() override;
  afx_msg void OnSysCommand(UINT nID, LPARAM lParam);
  afx_msg void OnPaint();
  afx_msg HCURSOR OnQueryDragIcon();
  afx_msg void OnValidFileSelectButtonClicked();
  afx_msg void OnExecuteButtonClicked();
  DECLARE_MESSAGE_MAP()
};
