#include "qt_tray_impl.h"

#if defined(WIN32)
// windows headers
#include <Windows.h>
#endif

// qt headers
#include <QBitmap>
#include <QDebug>
#include <QFileIconProvider>
#include <QFileInfo>
#include <QGuiApplication>
#if defined(WIN32)
#if QT_VERSION >= QT_VERSION_CHECK(6, 8, 0)
#else
#include <QtWinExtras/QtWinExtras>
#endif
#endif

// base
#include "x_plat_lib_name_base/display/display_util.h"
#include "x_plat_lib_name_base/log/logger.h"

#define MYWM_NOTIFYICON (WM_APP + 101)

namespace {
#if defined(WIN32)
const UINT q_uNOTIFYICONID = 0;

inline void qStringToLimitedWCharArray(QString in, wchar_t* target, int maxLength) {
  const int length = qMin(maxLength - 1, in.size());
  if (length < in.size()) in.truncate(length);
  in.toWCharArray(target);
  target[length] = wchar_t(0);
}

inline void initNotifyIconData(NOTIFYICONDATA& tnd) {  // NOLINT
  memset(&tnd, 0, sizeof(NOTIFYICONDATA));
  tnd.cbSize = sizeof(NOTIFYICONDATA);
  tnd.uVersion = NOTIFYICON_VERSION_4;
}
inline void setIconVisibility(NOTIFYICONDATA& tnd, bool v) {  // NOLINT
  tnd.uFlags |= NIF_STATE;
  tnd.dwStateMask = NIS_HIDDEN;
  tnd.dwState = v ? 0 : NIS_HIDDEN;
}
void setIconContents(NOTIFYICONDATA& tnd, const QString& tip, HICON hIcon) {  // NOLINT
  tnd.uFlags |= NIF_MESSAGE | NIF_ICON | NIF_TIP;
  tnd.uCallbackMessage = MYWM_NOTIFYICON;
  tnd.hIcon = hIcon;
  qStringToLimitedWCharArray(tip, tnd.szTip, sizeof(tnd.szTip) / sizeof(wchar_t));
}

bool sendTrayMessage(DWORD msg, HWND hwnd, const QString& tooltip, HICON hicon, bool isVisible) {
  NOTIFYICONDATA tnd;
  initNotifyIconData(tnd);
  tnd.uID = q_uNOTIFYICONID;
  tnd.hWnd = hwnd;
  tnd.uFlags = NIF_SHOWTIP;
  if (msg != NIM_DELETE && !isVisible) {
    setIconVisibility(tnd, isVisible);
  }
  if (msg == NIM_ADD || msg == NIM_MODIFY) {
    setIconContents(tnd, tooltip, hicon);
  }
  if (!Shell_NotifyIcon(msg, &tnd)) {
    return false;
  }
  return msg != NIM_ADD || Shell_NotifyIcon(NIM_SETVERSION, &tnd);
}

HICON CreateTrayIcon(int icon_id, int w, int h) {
  HMODULE hModule = GetModuleHandle(NULL);
  if (!hModule) {
    return nullptr;
  }

  HICON hIcon =
      static_cast<HICON>(LoadImage(hModule, MAKEINTRESOURCE(icon_id), IMAGE_ICON, w, h, LR_DEFAULTCOLOR | LR_SHARED));

  return hIcon;
}
void DestroyTrayIcon(void* icon) {
  if (!icon) {
    return;
  }
  HICON hicon = reinterpret_cast<HICON>(icon);
  if (hicon) {
    ::DestroyIcon(hicon);
  }
}

QIcon GetExeIcon() {
  QFileInfo sign_app_info(R"(qt_app.exe)");
  if (sign_app_info.isFile()) {
    return QFileIconProvider().icon(sign_app_info);
  } else {
    return QFileIconProvider().icon(QFileInfo(qApp->applicationFilePath()));
  }
}
#endif
}  // namespace

QtTrayImpl::QtTrayImpl(QObject* parent) : TrayImpl(parent) {
#if defined(WIN32)
  const QSize requested_size = QSize(GetSystemMetrics(SM_CXSMICON), GetSystemMetrics(SM_CYSMICON));
  init_icon_size_ = requested_size;
  last_icon_size_ = init_icon_size_;
  QIcon icon = GetExeIcon();
  tray_icon_.setIcon(icon);
#endif
  icon_tooltip_content_ = qApp->applicationName();
  tray_icon_.setToolTip(icon_tooltip_content_);

  exit_action_ = tray_menu_.addAction(QWidget::tr("tray_action_exit"));
  tray_icon_.setContextMenu(&tray_menu_);
}
QtTrayImpl::~QtTrayImpl() {
#if defined(WIN32)
  DestroyTrayIcon(tray_hicon_);
#endif
}

void QtTrayImpl::Show() { tray_icon_.show(); }
void QtTrayImpl::Hide() { tray_icon_.hide(); }

void QtTrayImpl::TestTrayIcon() {
#if defined(WIN32)
  LOG_INFO() << "";
  float dpi = X_PLAT_LIB_NAME_BASE::DisplayUtil::GetDpiScaleForPrimaryMonitor();
  QIcon icon = QIcon(":/x_plat_lib_name_base_app_logo.ico");
  const QSize requested_size = QSize(dpi * 16, dpi * 16);

  icon = QIcon(":/x_plat_lib_name_base_app_logo.ico");

  HWND tray_icon_hwnd = FindWindowW(nullptr, L"QTrayIconMessageWindow");
  if (tray_icon_hwnd) {
    DWORD msg = NIM_MODIFY;
#if QT_VERSION >= QT_VERSION_CHECK(6, 8, 0)
    HICON hicon = icon.pixmap(requested_size).toImage().toHICON();
#else
    HICON hicon = QtWin::toHICON(icon.pixmap(requested_size));
#endif
    sendTrayMessage(msg, tray_icon_hwnd, icon_tooltip_content_, hicon, true);
  }
#endif
}

void QtTrayImpl::UpdateTrayIcon() {
#if defined(WIN32)
  float dpi = X_PLAT_LIB_NAME_BASE::DisplayUtil::GetDpiScaleForPrimaryMonitor();
#if 0
  QIcon icon = QFileIconProvider().icon(QFileInfo(qApp->applicationFilePath()));
#endif
  // const QSize requestedSize = QSize(GetSystemMetrics(SM_CXSMICON), GetSystemMetrics(SM_CYSMICON));
  // Through testing, it was found that
  //   when the DPI is 1.0, the pixel size obtained using GetSystemMetrics(SM_CXSMICON) is 16x16.
  //   when the DPI is 1.25, the pixel size obtained using GetSystemMetrics(SM_CXSMICON) is 20x20.
  //   when the DPI is 1.50, the pixel size obtained using GetSystemMetrics(SM_CXSMICON) is 24x24.
  //   when the DPI is 1.75, the pixel size obtained using GetSystemMetrics(SM_CXSMICON) is 28x28.
  // We derived the following formula: tray_icon_width = dpi * 16.
  const QSize requested_size = QSize(dpi * 16, dpi * 16);
  if (last_icon_size_ == requested_size) {
    return;
  }
  last_icon_size_ = requested_size;

  HWND tray_icon_hwnd = FindWindowW(nullptr, L"QTrayIconMessageWindow");
  if (init_icon_size_ == requested_size) {
    DWORD msg = NIM_DELETE;
    HICON hicon = reinterpret_cast<HICON>(tray_hicon_);
    sendTrayMessage(msg, tray_icon_hwnd, icon_tooltip_content_, hicon, false);
    QIcon icon = GetExeIcon();
    tray_icon_.setIcon(icon);
    return;
  }
#if 0
  if (requested_size.width() < init_icon_size_.width() && requested_size.height() < init_icon_size_.height()) {
    QIcon icon = GetExeIcon();
    tray_icon_.setIcon(icon);
    return;
  }
#endif

  if (tray_icon_hwnd) {
    DWORD msg = NIM_MODIFY;
    HICON hicon = CreateTrayIcon(101, requested_size.width(), requested_size.height());
    if (hicon) {
      DestroyTrayIcon(tray_hicon_);
      tray_hicon_ = hicon;
      sendTrayMessage(msg, tray_icon_hwnd, icon_tooltip_content_, hicon, true);
    }
  }
#endif
}
