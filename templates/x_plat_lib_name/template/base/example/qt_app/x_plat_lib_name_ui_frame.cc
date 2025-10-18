#include "x_plat_lib_name_ui_frame.h"

#if defined(Q_OS_WIN)
// win headers
#include <Windows.h>
// win other headers
#include <Psapi.h>
#include <Tlhelp32.h>
#include <winternl.h>
#endif

#include <QDesktopServices>
#include <QDir>
#include <QJsonDocument>
#include <QKeyEvent>
#include <QMessageBox>
#include <QProcess>
#include <QRegExp>
#include <QUrl>

// base
#include "x_plat_lib_name_base/log/logger.h"
#include "x_plat_lib_name_base/process/process_util.h"
#include "x_plat_lib_name_qt_common/io/x_process.h"
#include "x_plat_lib_name_qt_common/x_plat_lib_name_qt_common.h"

// app
#include "crypto_util.h"
#include "file/file_controller.h"
#include "http_util.h"
#include "image/image_controller.h"
#include "openssl/openssl_util.h"
#include "spy/spy_dialog.h"
#include "tray/tray.h"
#include "ui_x_plat_lib_name_ui_frame.h"
#include "x_plat_lib_name_proto/x_plat_lib_name_proto.h"
#if defined(Q_OS_WIN)
#include "spy/dui_spy_dialog_win.h"
#endif

#if defined(Q_OS_WIN)
namespace {

std::wstring GetProcessCmdLineFromProcessId(DWORD process_id) {
  std::wstring cmd_line;

  HANDLE process_handle = OpenProcess(PROCESS_QUERY_INFORMATION | PROCESS_VM_READ, FALSE, process_id);
  if (!process_handle) {
    return cmd_line;
  }
  do {
    using NtQueryInformationProcessFunc =
        NTSTATUS(NTAPI*)(HANDLE ProcessHandle, PROCESSINFOCLASS ProcessInformationClass, PVOID ProcessInformation,
                         ULONG ProcessInformationLength, PULONG ReturnLength);
    static NtQueryInformationProcessFunc nt_query_information_process = nullptr;
    if (!nt_query_information_process) {
      HMODULE ntdll_module = GetModuleHandleW(L"ntdll.dll");
      if (!ntdll_module) {
        break;
      }
      nt_query_information_process =
          reinterpret_cast<NtQueryInformationProcessFunc>(GetProcAddress(ntdll_module, "NtQueryInformationProcess"));
    }

    if (!nt_query_information_process) {
      break;
    }

    PROCESS_BASIC_INFORMATION pbi{};
    ULONG return_length = 0;
    NTSTATUS status =
        nt_query_information_process(process_handle, ProcessBasicInformation, &pbi, sizeof(pbi), &return_length);
    if (!NT_SUCCESS(status)) {
      break;
    }
    PEB peb;
    if (!ReadProcessMemory(process_handle, pbi.PebBaseAddress, &peb, sizeof(peb), NULL)) {
      DWORD err_code = ::GetLastError();
      qInfo() << "[QProcess] ReadProcessMemory error code: " << err_code;
      break;
    }
    RTL_USER_PROCESS_PARAMETERS upp;
    if (!ReadProcessMemory(process_handle, peb.ProcessParameters, &upp, sizeof(upp), NULL)) {
      break;
    }

    cmd_line = std::wstring(upp.CommandLine.Length / sizeof(WCHAR), L'\0');
    if (!ReadProcessMemory(process_handle, upp.CommandLine.Buffer, cmd_line.data(), upp.CommandLine.Length, NULL)) {
      break;
    }
  } while (false);
  if (process_handle) {
    CloseHandle(process_handle);
  }
  return cmd_line;
}

std::list<DWORD> GetProcessIdByCmdLine(const QString& req_process_path_param, const QString& req_cmd_line) {
  std::list<DWORD> ids;

  QString req_process_path;
  if (!req_process_path_param.isEmpty()) {
    req_process_path = req_process_path_param;
  } else {
    int argc = 0;
    LPWSTR* argv = CommandLineToArgvW(req_cmd_line.toStdWString().c_str(), &argc);
    if (argv == nullptr) {
      return ids;
    }
    req_process_path = QString::fromStdWString(std::wstring(argv[0]));
  }

  HANDLE snapshot = ::CreateToolhelp32Snapshot(TH32CS_SNAPPROCESS, 0);
  if (NULL != snapshot && INVALID_HANDLE_VALUE != snapshot) {
    PROCESSENTRY32W entry;
    entry.dwSize = sizeof(entry);

    // enumerate processes
    if (::Process32FirstW(snapshot, &entry)) {
      do {
        // compare process name
        ids.push_back(entry.th32ProcessID);
      } while (::Process32NextW(snapshot, &entry));
    }

    // clean resource
    ::CloseHandle(snapshot);
  }

  std::list<DWORD> ret_ids;
  QString clean_req_process_path = QDir::cleanPath(req_process_path);
  QString clean_req_cmd_line = QDir::cleanPath(req_cmd_line);
  for (auto it = ids.begin(); it != ids.end(); ++it) {
    constexpr const int kProcessPathBufferLength = 2028;
    std::wstring process_path;
    std::wstring process_cmd_line;
    DWORD process_id = *it;
    HANDLE process_handle = ::OpenProcess(PROCESS_QUERY_INFORMATION, FALSE, process_id);
    if (process_handle != NULL && process_handle != INVALID_HANDLE_VALUE) {
      WCHAR buffer[kProcessPathBufferLength] = {0};
      ::GetModuleFileNameExW(process_handle, NULL, buffer, MAX_PATH);
      process_path = buffer;
      ::CloseHandle(process_handle);

      process_cmd_line = GetProcessCmdLineFromProcessId(process_id);

      QString clean_process_path = QDir::cleanPath(QString::fromStdWString(process_path));
      QString clean_process_cmd_line = QDir::cleanPath(QString::fromStdWString(process_cmd_line));
#if 1
      if (clean_req_process_path.compare(clean_process_path, Qt::CaseInsensitive) == 0 &&
          clean_req_cmd_line.compare(clean_process_cmd_line, Qt::CaseInsensitive) == 0) {
#else
      if (clean_req_cmd_line.compare(clean_process_cmd_line, Qt::CaseInsensitive) == 0) {
#endif
        qInfo() << "QProcess hit " << clean_process_path << " " << clean_process_cmd_line;
        ret_ids.push_back(process_id);
      }
    }
  }

  return ret_ids;
}

void TestGetProcessIdByCmdLine() {
  QString req_exe_path;  // = QApplication::applicationFilePath();
  QString req_command_line = QString::fromStdWString(std::wstring(GetCommandLineW()));

  GetProcessIdByCmdLine(req_exe_path, req_command_line);
}
}  // namespace
#endif

XPlatLibNameFrame::XPlatLibNameFrame(QWidget* parent) : QMainWindow(parent), ui_(new Ui::XPlatLibNameFrame) {
  ui_->setupUi(this);

  {
    std::string app_title_key = "";
    setWindowTitle(QWidget::tr(app_title_key.c_str()));

    ui_->menuFeat->setTitle(QWidget::tr("Feat"));
    ui_->actionTray->setText(QWidget::tr("Tray"));
    ui_->actionTray->setToolTip(QWidget::tr("Test Tray"));

    ui_->menuHelp->setTitle(QWidget::tr("Help"));
    ui_->actionAbout->setText(QWidget::tr("About"));
    ui_->actionAbout->setToolTip(QWidget::tr("About"));
    ui_->actionExit->setText(QWidget::tr("Exit"));
    ui_->actionExit->setToolTip(QWidget::tr("Exit"));
    ui_->actionOpenLogFolder->setText(QWidget::tr("Log"));
    ui_->actionOpenLogFolder->setToolTip(QWidget::tr("Log"));

    ui_->menuCrypto->setTitle(QWidget::tr("crypto"));
    ui_->actionDecrypt->setText(QWidget::tr("decrypt"));
    ui_->actionDecrypt->setToolTip(QWidget::tr("decrypt"));
    ui_->actionEncrypt->setText(QWidget::tr("encrypt"));
    ui_->actionEncrypt->setToolTip(QWidget::tr("encrypt"));

    ui_->menuNet->setTitle(QWidget::tr("net"));
    ui_->actionHttpGet->setText(QWidget::tr("http get"));
    ui_->actionHttpHead->setText(QWidget::tr("http head"));

    ui_->menuImage->setTitle(QWidget::tr("image"));
    ui_->actionIcoToPng->setText(QWidget::tr("Ico To Png"));
    ui_->actionIcoToPng->setToolTip(QWidget::tr("Convert ico to png"));

    ui_->menuThirdParty->setTitle(QWidget::tr("ThirdParty"));
    ui_->actionOpenssl->setText(QWidget::tr("Openssl"));
    ui_->actionOpenssl->setToolTip(QWidget::tr("Test Openssl"));

    ui_->menuFile->setTitle(QWidget::tr("File"));
    ui_->actionFileMove->setText(QWidget::tr("FileMove"));
    ui_->actionFileMove->setToolTip(QWidget::tr("Test Move File"));
    ui_->actionFileCategory->setText(QWidget::tr("FileCategory"));
    ui_->actionFileCategory->setToolTip(QWidget::tr("Test Category File"));
    ui_->actionFileUnzip->setText(QWidget::tr("FileUnzip"));
    ui_->actionFileUnzip->setToolTip(QWidget::tr("Test Unzip File"));

    ui_->actionHook->setText(QWidget::tr("Hook"));
    ui_->actionHook->setToolTip(QWidget::tr("Hook Exe Process"));

    ui_->actionFileZlib->setText(QWidget::tr("FileZlib"));
    ui_->actionFileZlib->setToolTip(QWidget::tr("Test Zlib File"));
  }

  connect(ui_->actionConfirm, &QAction::triggered, this, &XPlatLibNameFrame::OnConfirm);
  connect(ui_->actionTray, &QAction::triggered, this, &XPlatLibNameFrame::OnTray);

  connect(ui_->actionExit, &QAction::triggered, this, &XPlatLibNameFrame::OnExit);
  connect(ui_->actionAbout, &QAction::triggered, this, &XPlatLibNameFrame::OnAbout);
  connect(ui_->actionOpenLogFolder, &QAction::triggered, this, &XPlatLibNameFrame::OnOpenLogFolder);

  connect(ui_->actionDecrypt, &QAction::triggered, this, &XPlatLibNameFrame::OnDecrypt);
  connect(ui_->actionEncrypt, &QAction::triggered, this, &XPlatLibNameFrame::OnEncrypt);

  connect(ui_->actionHttpGet, &QAction::triggered, this, &XPlatLibNameFrame::OnHttpGet);
  connect(ui_->actionHttpHead, &QAction::triggered, this, &XPlatLibNameFrame::OnHttpHead);

  connect(ui_->actionIcoToPng, &QAction::triggered, this, &XPlatLibNameFrame::OnIcoToPng);

  connect(ui_->actionOpenssl, &QAction::triggered, this, &XPlatLibNameFrame::OnOpenssl);

  connect(ui_->actionFileMove, &QAction::triggered, this, &XPlatLibNameFrame::OnFileMove);
  connect(ui_->actionFileCategory, &QAction::triggered, this, &XPlatLibNameFrame::OnFileCategory);
  connect(ui_->actionFileUnzip, &QAction::triggered, this, &XPlatLibNameFrame::OnFileUnzip);

  connect(ui_->actionHook, &QAction::triggered, this, &XPlatLibNameFrame::OnHook);

  connect(ui_->actionProto, &QAction::triggered, this, &XPlatLibNameFrame::OnProtobuf);

  connect(ui_->actionFileZlib, &QAction::triggered, this, &XPlatLibNameFrame::OnFileZlib);
}

XPlatLibNameFrame::~XPlatLibNameFrame() { delete ui_; }

void XPlatLibNameFrame::closeEvent(QCloseEvent* /*event*/) {}

void XPlatLibNameFrame::OnConfirm() {}

void XPlatLibNameFrame::OnTray() {
  LOG_TRACE() << "";
  Tray::GetInstance().TestTrayIcon();
}

void XPlatLibNameFrame::OnExit() { QCoreApplication::quit(); }

void XPlatLibNameFrame::OnAbout() {
#if defined(Q_OS_WIN)
  TestGetProcessIdByCmdLine();
#endif
  X_PLAT_LIB_NAME_BASE::ProcessUtil::CollectRunningProcessInfo();

  {
    bool needCreateAsUser = true;
    const wchar_t* applicationNamePtr = L"";
    const wchar_t* arguments = L" 7z.exe l ll";

    QString applicationName;
    if (applicationNamePtr) {
      applicationName = QString::fromStdWString(applicationNamePtr);
    }
    if (applicationName.isEmpty() && arguments) {
      QString argListStr = QString::fromStdWString(arguments);
      QString trimmedStr = argListStr.trimmed();
      QStringList argsList = trimmedStr.split(QRegularExpression("\\s+"), Qt::SkipEmptyParts);
      if (argsList.size() > 0) {
        applicationName = argsList.first();
      }
    }
    if (applicationName.length() >= 6 && applicationName.right(6) == "7z.exe") {
      needCreateAsUser = true;
    }
  }

  QMessageBox::information(this, QString(QWidget::tr("About")), X_PLAT_LIB_NAME_QT_COMMON::GetVersion());

  // test
  constexpr const char kZipPath[] = R"(F:\setup\rpg_2.7.0\StarRail_2.7.0.7z.001)";

  X_PLAT_LIB_NAME_QT_COMMON::QProcess p;
  QStringList args;
  args.append("l");
  args.append(kZipPath);
  p.start("7z.exe", args);
  p.waitForStarted();
  p.waitForFinished();

  QString strOutput = QString::fromLocal8Bit(p.readAllStandardOutput());
  QStringList strLines = strOutput.split("\r\n", Qt::SkipEmptyParts);

  if (strLines.isEmpty()) {
    LOG_ERROR() << kZipPath << " size is 0; " << p.errorString().toStdString();
    return;
  }
  LOG_TRACE() << strLines.last().trimmed().toStdString();
  QString strTotalSize = strLines.last().trimmed().split(" ", Qt::SkipEmptyParts).last();
  LOG_INFO() << kZipPath << " size is " << strTotalSize.toStdString();
}

void XPlatLibNameFrame::OnOpenLogFolder() {
  QString log_folder_path = QString::fromStdString(X_PLAT_LIB_NAME_BASE::Logger::GetInstance()->GetLogFolder());
  QStringList args;
  QString logFilePath = QDir::toNativeSeparators(QString("%1/qt_app.log").arg(log_folder_path));

  bool openRet = false;
#if defined(Q_OS_WIN)
  // Windows Explorer
  args << "/select," << logFilePath;
  openRet = QProcess::startDetached("explorer", args, log_folder_path);
#elif defined(Q_OS_MAC)
  // macOS Finder
  args << "-R" << logFilePath;
  openRet = QProcess::startDetached("open", args, log_folder_path);
#elif defined(Q_OS_LINUX)
  // Linux (depends on the file manager)
  args << logFilePath;
  openRet = QProcess::startDetached("xdg-open", args, log_folder_path);
#else
  qWarning() << "Unsupported OS";
#endif

  if (openRet) {
    LOG_INFO() << "open log folder success";
  } else {
    LOG_WARN() << "open log folder failed";
  }
}

void XPlatLibNameFrame::OnDecrypt() {
  QString resp_json_str = CryptoUtil::DecryptAppData();
  ui_->outputEdit->setText(QJsonDocument::fromJson(resp_json_str.toUtf8()).toJson(QJsonDocument::Indented));
}
void XPlatLibNameFrame::OnEncrypt() {
  LOG_INFO() << "";
  QFileInfo file_info(QApplication::applicationFilePath());
  if (!file_info.exists()) {
    LOG_WARN() << "not exist";
  }
  LOG_INFO() << "";
}

void XPlatLibNameFrame::OnHttpGet() {
  QString resp_json_str = HttpUtil::SyncHttpGetGames();
  ui_->outputEdit->setText(QJsonDocument::fromJson(resp_json_str.toUtf8()).toJson(QJsonDocument::Indented));
}
void XPlatLibNameFrame::OnHttpHead() {
  QString resp_json_str = HttpUtil::SyncHttpGetBaidu();
  ui_->outputEdit->setText(resp_json_str);
}

void XPlatLibNameFrame::OnIcoToPng() {
  LOG_TRACE() << "";
  ImageController::GetInstance().ConvertIcoToPngs();
}

void XPlatLibNameFrame::OnOpenssl() {
  LOG_TRACE() << "";
  OpensslUtil::TestOpenssl();
}

void XPlatLibNameFrame::OnFileMove() {
  LOG_TRACE() << "";
  FileController::GetInstance().TestFileMove();
}

void XPlatLibNameFrame::OnFileCategory() {
  LOG_TRACE() << "";
  FileController::GetInstance().TestFileCategory();
}

void XPlatLibNameFrame::OnFileUnzip() {
  LOG_TRACE() << "";
  FileController::GetInstance().TestFileUnzip();
}

void XPlatLibNameFrame::OnHook() {
  LOG_TRACE() << "";
#if defined(Q_OS_WINDOWS)
  X_PLAT_LIB_NAME_WIN_UIKIT::DuiWindowFinder::ReqInfo req_info;
  req_info.main_window_hwnd = reinterpret_cast<void*>(winId());
  req_info.description = QWidget::tr("Hook Tool Description").toStdWString();
  req_info.accept_button_text = QWidget::tr("Hook").toStdWString();
  DuiSpyDialog wnd_finder;
  wnd_finder.SetReqInfo(req_info);
  if (wnd_finder.Exec() != X_PLAT_LIB_NAME_WIN_UIKIT::DuiWindowFinder::kAccepted) {
    return;
  }
  auto resp_info = wnd_finder.GetRespInfo();
  if (!resp_info.found_window_hwnd) {
    return;
  }
#else
  SpyDialog dialog;
  dialog.exec();
#endif
}

void XPlatLibNameFrame::OnProtobuf() {
  LOG_TRACE() << "";
  X_PLAT_LIB_NAME_PROTO::TestProtoBuf();
}

void XPlatLibNameFrame::OnFileZlib() {
  LOG_TRACE() << "";
  FileController::GetInstance().TestFileZlib();
}
