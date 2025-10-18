#include "x_plat_lib_name_ui_frame.h"

#include <QDesktopServices>
#include <QDir>
#include <QKeyEvent>
#include <QMessageBox>
#include <QProcess>
#include <QUrl>

#include "ui_x_plat_lib_name_ui_frame.h"
#include "x_plat_lib_name/x_plat_lib_name.h"
#include "x_plat_lib_name_base/log/logger.h"
#include "x_plat_lib_name_lang_manager.h"

XPlatLibNameFrame::XPlatLibNameFrame(QWidget* parent) : QMainWindow(parent), ui_(new Ui::XPlatLibNameFrame) {
  ui_->setupUi(this);

  {
    std::string app_title_key = XPlatLibNameLangManager::GetInstance().GetLangModel().app_title_key;
    setWindowTitle(QWidget::tr(app_title_key.c_str()));

    ui_->menuFeat->setTitle(QWidget::tr("Feat"));
    ui_->menuHelp->setTitle(QWidget::tr("Help"));
    ui_->actionAbout->setText(QWidget::tr("About"));
    ui_->actionAbout->setToolTip(QWidget::tr("About"));
    ui_->actionExit->setText(QWidget::tr("Exit"));
    ui_->actionExit->setToolTip(QWidget::tr("Exit"));
    ui_->actionOpenLogFolder->setText(QWidget::tr("Log"));
    ui_->actionOpenLogFolder->setToolTip(QWidget::tr("Log"));
  }

  connect(ui_->actionConfirm, &QAction::triggered, this, &XPlatLibNameFrame::OnConfirm);
  connect(ui_->actionExit, &QAction::triggered, this, &XPlatLibNameFrame::OnExit);
  connect(ui_->actionAbout, &QAction::triggered, this, &XPlatLibNameFrame::OnAbout);
  connect(ui_->actionOpenLogFolder, &QAction::triggered, this, &XPlatLibNameFrame::OnOpenLogFolder);
}

XPlatLibNameFrame::~XPlatLibNameFrame() { delete ui_; }

void XPlatLibNameFrame::closeEvent(QCloseEvent* /*event*/) {}

void XPlatLibNameFrame::OnConfirm() {}

void XPlatLibNameFrame::OnExit() { QCoreApplication::quit(); }

void XPlatLibNameFrame::OnAbout() {
  QMessageBox::information(this, QString(QWidget::tr("About")), X_PLAT_LIB_NAME::GetVersion());
}

void XPlatLibNameFrame::OnOpenLogFolder() {
  QString log_folder_path = QString::fromStdString(X_PLAT_LIB_NAME_BASE::Logger::GetInstance()->GetLogFolder());
  QStringList args;
  args << "/select," << QDir::toNativeSeparators(QString("%1/x_plat_lib_name.log").arg(log_folder_path));
  if (QProcess::startDetached("explorer", args, log_folder_path)) {
    LOG_INFO() << "open log folder success";
  } else {
    LOG_WARN() << "open log folder failed";
  }
}
