#include "x_plat_lib_name_app_dlg.h"

#include <filesystem>
#include <locale>
#include <string>

#include "afxdialogex.h"
#include "stdafx.h"
#include "x_plat_lib_name_app.h"
#include "x_plat_lib_name_app_resource.h"
#include "x_plat_lib_name_base/log/logger.h"
#include "x_plat_lib_name_base/string/string_util.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#endif

// CAboutDlg dialog used for App About

class CAboutDlg : public CDialogEx {
 public:
  CAboutDlg();

// Dialog Data
#ifdef AFX_DESIGN_TIME
  enum { IDD = IDD_ABOUTBOX };
#endif

 protected:
  virtual void DoDataExchange(CDataExchange* pDX);  // DDX/DDV support

  // Implementation
 protected:
  DECLARE_MESSAGE_MAP()
};

CAboutDlg::CAboutDlg() : CDialogEx(IDD_ABOUTBOX) {}

void CAboutDlg::DoDataExchange(CDataExchange* pDX) { CDialogEx::DoDataExchange(pDX); }

BEGIN_MESSAGE_MAP(CAboutDlg, CDialogEx)
END_MESSAGE_MAP()

// CXPlatLibNameDlg dialog

CXPlatLibNameDlg::CXPlatLibNameDlg(CWnd* pParent /*=NULL*/) : CDialogEx(IDD_X_PLAT_LIB_NAME_MFCAPP_DIALOG, pParent) {
  hicon_ = AfxGetApp()->LoadIcon(IDR_MAINFRAME);
}

void CXPlatLibNameDlg::DoDataExchange(CDataExchange* pDX) {
  CDialogEx::DoDataExchange(pDX);
  DDX_Control(pDX, IDC_SEL_FILE_BUTTON, valid_file_select_btn_);
  DDX_Control(pDX, IDC_EXECUTE, execute_btn_);
  DDX_Control(pDX, IDC_SEL_FILE_EDIT, valid_file_selete_edit_);
}

BEGIN_MESSAGE_MAP(CXPlatLibNameDlg, CDialogEx)
ON_WM_SYSCOMMAND()
ON_WM_PAINT()
ON_WM_QUERYDRAGICON()
ON_BN_CLICKED(IDC_SEL_FILE_BUTTON, OnValidFileSelectButtonClicked)
ON_BN_CLICKED(IDC_EXECUTE, OnExecuteButtonClicked)
END_MESSAGE_MAP()

// CXPlatLibNameDlg message handlers

BOOL CXPlatLibNameDlg::OnInitDialog() {
  CDialogEx::OnInitDialog();

  // Add "About..." menu item to system menu.

  // IDM_ABOUTBOX must be in the system command range.
  ASSERT((IDM_ABOUTBOX & 0xFFF0) == IDM_ABOUTBOX);
  ASSERT(IDM_ABOUTBOX < 0xF000);

  CMenu* sys_menu = GetSystemMenu(FALSE);
  if (sys_menu != NULL) {
    BOOL is_name_valid = FALSE;
    CString about_menu_desc;
    is_name_valid = about_menu_desc.LoadString(IDS_ABOUTBOX);
    ASSERT(is_name_valid);
    if (!about_menu_desc.IsEmpty()) {
      sys_menu->AppendMenu(MF_SEPARATOR);
      sys_menu->AppendMenu(MF_STRING, IDM_ABOUTBOX, about_menu_desc);
    }
  }

  if (sys_menu != nullptr) {
    BOOL is_name_valid = FALSE;
    CString menu_desc;
    is_name_valid = menu_desc.LoadString(IDS_OPEN_LOG_FOLDER);
    ASSERT(is_name_valid);
    if (!menu_desc.IsEmpty()) {
      sys_menu->AppendMenu(MF_SEPARATOR);
      sys_menu->AppendMenu(MF_STRING, IDM_OPEN_LOG_FOLDER, menu_desc);
    }
  }

  // Set the icon for this dialog.  The framework does this automatically
  //  when the application's main window is not a dialog
  if (hicon_) {
    SetIcon(hicon_, TRUE);   // Set big icon
    SetIcon(hicon_, FALSE);  // Set small icon
  }

  // TODO(mfc): Add extra initialization here
  execute_btn_.EnableWindow(FALSE);

  return TRUE;  // return TRUE  unless you set the focus to a control
}

void CXPlatLibNameDlg::OnSysCommand(UINT nID, LPARAM lParam) {
  if (nID == IDM_ABOUTBOX) {
    CAboutDlg dlgAbout;
    dlgAbout.DoModal();
  } else if (nID == IDM_OPEN_LOG_FOLDER) {
    std::string utf8_log_folder_path = X_PLAT_LIB_NAME_BASE::Logger::GetInstance()->GetLogFolder();
    std::wstring utf16_log_folder_path = X_PLAT_LIB_NAME_BASE::StringUtil::Utf8ToUtf16(utf8_log_folder_path);
    HWND main_dlg_hwnd = GetSafeHwnd();
    HINSTANCE hinst =
        ShellExecuteW(main_dlg_hwnd, L"explore", utf16_log_folder_path.c_str(), nullptr, nullptr, SW_SHOWNORMAL);
    INT_PTR hinst_ret = reinterpret_cast<INT_PTR>(hinst);
    if (hinst_ret > 32) {
      LOG_INFO() << "open log folder by ShellExecuteW success";
    } else {
      LOG_INFO() << "open log folder by ShellExecuteW failed: " << hinst_ret;
    }
  } else {
    CDialogEx::OnSysCommand(nID, lParam);
  }
}

// If you add a minimize button to your dialog, you will need the code below
//  to draw the icon.  For MFC applications using the document/view model,
//  this is automatically done for you by the framework.

void CXPlatLibNameDlg::OnPaint() {
  if (IsIconic()) {
    CPaintDC dc(this);  // device context for painting

    SendMessage(WM_ICONERASEBKGND, reinterpret_cast<WPARAM>(dc.GetSafeHdc()), 0);

    // Center icon in client rectangle
    int cxIcon = GetSystemMetrics(SM_CXICON);
    int cyIcon = GetSystemMetrics(SM_CYICON);
    CRect rect;
    GetClientRect(&rect);
    int x = (rect.Width() - cxIcon + 1) / 2;
    int y = (rect.Height() - cyIcon + 1) / 2;

    // Draw the icon
    dc.DrawIcon(x, y, hicon_);
  } else {
    CDialogEx::OnPaint();
  }
}

// The system calls this function to obtain the cursor to display while the user
// drags the minimized window.
HCURSOR CXPlatLibNameDlg::OnQueryDragIcon() { return static_cast<HCURSOR>(hicon_); }

void CXPlatLibNameDlg::OnValidFileSelectButtonClicked() {
  OPENFILENAMEW ofn;              // common dialog box structure
  wchar_t file_name_buffer[260];  // buffer for file name
  HWND hwnd = nullptr;            // owner window

  hwnd = GetSafeHwnd();

  // Initialize OPENFILENAME
  ZeroMemory(&ofn, sizeof(ofn));
  ofn.lStructSize = sizeof(ofn);
  ofn.hwndOwner = hwnd;
  ofn.lpstrFile = file_name_buffer;
  // Set lpstrFile[0] to '\0' so that GetOpenFileName does not
  // use the contents of file_name_buffer to initialize itself.
  ofn.lpstrFile[0] = L'\0';
  ofn.nMaxFile = sizeof(file_name_buffer);
  ofn.lpstrFilter = L"All\0*.*\0Text\0*.TXT\0";
  ofn.nFilterIndex = 1;
  ofn.lpstrFileTitle = NULL;
  ofn.nMaxFileTitle = 0;
  ofn.lpstrInitialDir = file_selete_folder_.empty() ? nullptr : file_selete_folder_.c_str();
  ofn.Flags = OFN_PATHMUSTEXIST | OFN_FILEMUSTEXIST;

  auto get_last_error_msg = []() -> std::wstring {
    DWORD err_code = GetLastError();

    LPWSTR err_buff_ptr = nullptr;
    FormatMessageW(FORMAT_MESSAGE_ALLOCATE_BUFFER | FORMAT_MESSAGE_FROM_SYSTEM | FORMAT_MESSAGE_IGNORE_INSERTS, NULL,
                   err_code, MAKELANGID(LANG_NEUTRAL, SUBLANG_DEFAULT), (LPWSTR)&err_buff_ptr, 0, NULL);

    std::wstring err_msg = L"Unable to get error message for ";
    err_msg += std::to_wstring(err_code);
    if (err_buff_ptr) {
      err_msg = err_buff_ptr;
      LocalFree(err_buff_ptr);
    }
    return err_msg;
  };

  // Display the Open dialog box.
  std::wstring file_content = L" not selected valid file";
  if (GetOpenFileName(&ofn) == TRUE) {
    do {
      file_selete_path_ = ofn.lpstrFile;
      valid_file_selete_edit_.SetWindowTextW(ofn.lpstrFile);
      std::filesystem::path fs_file_path(file_selete_path_);
      file_selete_folder_ = fs_file_path.parent_path().wstring();
      execute_btn_.EnableWindow(TRUE);

      HANDLE hf = nullptr;  // file handle
      hf = CreateFileW(ofn.lpstrFile, GENERIC_READ, 0, (LPSECURITY_ATTRIBUTES)NULL, OPEN_EXISTING,
                       FILE_ATTRIBUTE_NORMAL, (HANDLE)NULL);
      if (hf == INVALID_HANDLE_VALUE) {
        file_content = get_last_error_msg();
        break;
      }

      constexpr const int kBinaryBuffLen = 256;
      char binary_buff[kBinaryBuffLen + 1] = {0};
      DWORD bytes_read = 0;
      if (!ReadFile(hf, binary_buff, kBinaryBuffLen, &bytes_read, NULL)) {
        file_content = get_last_error_msg();
        CloseHandle(hf);
        break;
      }

      file_content = L"";
      for (int i = 0; i < kBinaryBuffLen; i++) {
        file_content.append(std::to_wstring(binary_buff[i]));
      }

      CloseHandle(hf);
    } while (false);
  }

  ::MessageBoxW(hwnd, file_content.c_str(), L" file result", MB_ICONINFORMATION);
}

void CXPlatLibNameDlg::OnExecuteButtonClicked() {
  HWND hwnd = GetSafeHwnd();

  ::MessageBoxW(hwnd, file_selete_path_.c_str(), L"valid file name", MB_ICONINFORMATION);
}
