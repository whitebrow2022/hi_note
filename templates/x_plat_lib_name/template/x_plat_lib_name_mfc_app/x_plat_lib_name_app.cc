#include "x_plat_lib_name_app.h"

#include "stdafx.h"
#include "x_plat_lib_name/x_plat_lib_name.h"
#include "x_plat_lib_name_app_dlg.h"
#include "x_plat_lib_name_base/log/logger.h"
#include "x_plat_lib_name_base/string/string_util.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#endif

// CXPlatLibNameApp

BEGIN_MESSAGE_MAP(CXPlatLibNameApp, CWinApp)
ON_COMMAND(ID_HELP, &CWinApp::OnHelp)
END_MESSAGE_MAP()

// CXPlatLibNameApp construction

CXPlatLibNameApp::CXPlatLibNameApp() : CWinApp() {
  // support Restart Manager
  m_dwRestartManagerSupportFlags = AFX_RESTART_MANAGER_SUPPORT_RESTART;

  // TODO(mfc): add construction code here,
  // Place all significant initialization in InitInstance
}

// The one and only CXPlatLibNameApp object

CXPlatLibNameApp the_app;

// CXPlatLibNameApp initialization

BOOL CXPlatLibNameApp::InitInstance() {
  std::string log_dir = X_PLAT_LIB_NAME_BASE::Logger::GetDefaultLogDirPath();
  std::string log_full_path = log_dir + "\\x_plat_lib_name_app.log";
  X_PLAT_LIB_NAME_BASE::Logger::GetInstance()->InitLog(log_full_path);
  LOG_INFO() << "x_plat_lib_name version: " << X_PLAT_LIB_NAME::GetVersion();

  // InitCommonControlsEx() is required on Windows XP if an application
  // manifest specifies use of ComCtl32.dll version 6 or later to enable
  // visual styles.  Otherwise, any window creation will fail.
  INITCOMMONCONTROLSEX InitCtrls;
  InitCtrls.dwSize = sizeof(InitCtrls);
  // Set this to include all the common control classes you want to use
  // in your application.
  InitCtrls.dwICC = ICC_WIN95_CLASSES;
  InitCommonControlsEx(&InitCtrls);

  CWinApp::InitInstance();

  AfxEnableControlContainer();

  // Create the shell manager, in case the dialog contains
  // any shell tree view or shell list view controls.
  CShellManager* pShellManager = new CShellManager;

  // Activate "Windows Native" visual manager for enabling themes in MFC
  // controls
  CMFCVisualManager::SetDefaultManager(RUNTIME_CLASS(CMFCVisualManagerWindows));

  // Standard initialization
  // If you are not using these features and wish to reduce the size
  // of your final executable, you should remove from the following
  // the specific initialization routines you do not need
  // Change the registry key under which our settings are stored
  // TODO(mfc): You should modify this string to be something appropriate
  // such as the name of your company or organization
  SetRegistryKey(_T("Local AppWizard-Generated Applications"));

  CXPlatLibNameDlg dlg;
  m_pMainWnd = &dlg;
  LOG_INFO() << " will show dlg";
  INT_PTR nResponse = dlg.DoModal();
  if (nResponse == IDOK) {
    // TODO(mfc): Place code here to handle when the dialog is
    //  dismissed with OK
    LOG_INFO() << " ok dlg";
  } else if (nResponse == IDCANCEL) {
    // TODO(mfc): Place code here to handle when the dialog is
    //  dismissed with Cancel
    LOG_INFO() << " cancel dlg";
  } else if (nResponse == -1) {
    TRACE(traceAppMsg, 0,
          "Warning: dialog creation failed, so application is terminating "
          "unexpectedly.\n");
    TRACE(traceAppMsg, 0,
          "Warning: if you are using MFC controls on the dialog, you cannot "
          "#define _AFX_NO_MFC_CONTROLS_IN_DIALOGS.\n");
  }

  // Delete the shell manager created above.
  if (pShellManager != NULL) {
    delete pShellManager;
  }

#ifndef _AFXDLL
  ControlBarCleanUp();
#endif

  X_PLAT_LIB_NAME_BASE::Logger::GetInstance()->UnInitLog();
  X_PLAT_LIB_NAME_BASE::Logger::GetInstance()->Destroy();

  // Since the dialog has been closed, return FALSE so that we exit the
  //  application, rather than start the application's message pump.
  return FALSE;
}
