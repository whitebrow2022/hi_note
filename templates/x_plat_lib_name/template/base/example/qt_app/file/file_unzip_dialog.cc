#include "file_unzip_dialog.h"

#include <QFileDialog>
#include <QIcon>
#include <QtWidgets>

// base
#include "x_plat_lib_name_base/log/logger.h"
#include "x_plat_lib_name_qt_common/archive/process_7z_worker.h"
#include "x_plat_lib_name_qt_common/common/user_defaults_manager.h"

using X_PLAT_LIB_NAME_QT_COMMON::UserDefaultsManager;

namespace {
constexpr const char kSrcArchivePathKey[] = "src_archive_path_selected";
constexpr const char kDstArchiveDirKey[] = "dst_archive_dir_selected";
}  // namespace

FileUnzipWidget::FileUnzipWidget(const QString& name, QWidget* parent) : QWidget(parent) {
  setObjectName(name);

  setAttribute(Qt::WA_StyledBackground, true);

#if defined(WIN32)
  setFixedHeight(140);
#else
  setFixedHeight(200);
#endif

  setStyleSheet(R"(
FileUnzipWidget {
  border: 2px solid red;
}
)");

  // src dir
  src_dir_label_ = new QLabel(QWidget::tr("File Unzip Src Path:"));
  src_dir_edit_ = new QLineEdit();
  src_dir_edit_->setReadOnly(true);
  src_dir_edit_->setPlaceholderText(QWidget::tr("File Unzip Src Path"));
  src_dir_btn_ = new QPushButton(QWidget::tr("Browse"));
  QHBoxLayout* src_dir_layout = new QHBoxLayout;
  src_dir_layout->addWidget(src_dir_label_);
  src_dir_layout->addWidget(src_dir_edit_);
  src_dir_layout->addWidget(src_dir_btn_);
  src_dir_layout->setStretch(0, 0);
  src_dir_layout->setStretch(1, 1);
  src_dir_layout->setStretch(2, 0);

  // dst dir
  dst_dir_label_ = new QLabel(QWidget::tr("File Unzip Dst Path:"));
  dst_dir_edit_ = new QLineEdit();
  dst_dir_edit_->setReadOnly(true);
  dst_dir_edit_->setPlaceholderText(QWidget::tr("File Unzip Dst Path"));
  dst_dir_btn_ = new QPushButton(QWidget::tr("Browse"));
  QHBoxLayout* dst_dir_layout = new QHBoxLayout;
  dst_dir_layout->addWidget(dst_dir_label_);
  dst_dir_layout->addWidget(dst_dir_edit_);
  dst_dir_layout->addWidget(dst_dir_btn_);
  dst_dir_layout->setStretch(0, 0);
  dst_dir_layout->setStretch(1, 1);
  dst_dir_layout->setStretch(2, 0);

  // progress
  QLabel* src_to_dst_label_ = new QLabel(QWidget::tr("Unzip Progress:"));
  src_to_dst_progress_ = new QProgressBar(this);
  src_to_dst_progress_->setRange(0, 100);
  QHBoxLayout* src_to_dst_layout = new QHBoxLayout;
  src_to_dst_layout->addWidget(src_to_dst_label_);
  src_to_dst_layout->addWidget(src_to_dst_progress_);
  QVBoxLayout* progress_layout = new QVBoxLayout;
  progress_layout->addLayout(src_to_dst_layout);

  // move
  move_btn_ = new QPushButton(QWidget::tr("Do Unzip"));
  cancel_btn_ = new QPushButton(QWidget::tr("Cancel Unzip"));
  button_box_ = new QDialogButtonBox(Qt::Horizontal);
  button_box_->addButton(cancel_btn_, QDialogButtonBox::ActionRole);
  button_box_->addButton(move_btn_, QDialogButtonBox::ActionRole);
  QHBoxLayout* bottom_layout = new QHBoxLayout;
  bottom_layout->addStretch();
  bottom_layout->addWidget(button_box_);

  // all
  QVBoxLayout* main_layout = new QVBoxLayout;
  main_layout->addLayout(src_dir_layout);
  main_layout->addLayout(dst_dir_layout);
  main_layout->addStretch();
  main_layout->addLayout(progress_layout);
  main_layout->addStretch();
  main_layout->addLayout(bottom_layout);

  setLayout(main_layout);

  // setMinimumSize(600, 400);

  // connect
  connect(src_dir_btn_, &QPushButton::clicked, this, &FileUnzipWidget::OnSrcDirBrowse);
  connect(dst_dir_btn_, &QPushButton::clicked, this, &FileUnzipWidget::OnDstDirBrowse);
  connect(move_btn_, &QPushButton::clicked, this, &FileUnzipWidget::OnMoveBtnClicked);
  connect(cancel_btn_, &QPushButton::clicked, this, &FileUnzipWidget::OnCancelBtnClicked);

  QString last_src_path = UserDefaultsManager::GetInstance().GetValue(GetSrcArchivePathKey());
  if (QFileInfo(last_src_path).isFile()) {
    src_dir_edit_->setText(last_src_path);
  }
  QString last_dst_path = UserDefaultsManager::GetInstance().GetValue(GetDstArchiveDirKey());
  {
    dst_dir_edit_->setText(last_dst_path);
  }
}

FileUnzipWidget::~FileUnzipWidget() {
  StopMove();
  if (worker_) {
    worker_->deleteLater();
  }
  worker_ = nullptr;
}

void FileUnzipWidget::StartMove(const QString& src_dir, const QString& dst_dir) {
  if (!worker_) {
    worker_ = new X_PLAT_LIB_NAME_QT_COMMON::Process7zWorker();
    connect(worker_, &X_PLAT_LIB_NAME_QT_COMMON::Process7zWorker::UnzipFinished, this,
            &FileUnzipWidget::OnFileUnzipFinished);
    connect(worker_, &X_PLAT_LIB_NAME_QT_COMMON::Process7zWorker::UnzipProgress, this,
            &FileUnzipWidget::OnFileUnzipProgress);
    connect(worker_, &X_PLAT_LIB_NAME_QT_COMMON::Process7zWorker::UnzipError, this, &FileUnzipWidget::OnFileUnzipError);
  }

  worker_->Start(src_dir, dst_dir);
}
void FileUnzipWidget::StopMove() {
  if (worker_) {
    worker_->Stop();
  }
}

QString FileUnzipWidget::GetSrcArchivePathKey() const {
  return QString("%1_%2").arg(objectName()).arg(kSrcArchivePathKey);
}
QString FileUnzipWidget::GetDstArchiveDirKey() const {
  return QString("%1_%2").arg(objectName()).arg(kDstArchiveDirKey);
}

void FileUnzipWidget::OnSrcDirBrowse() {
  QFileDialog dialog;
  dialog.setFileMode(QFileDialog::ExistingFile);
  dialog.setOption(QFileDialog::ReadOnly);
  dialog.setDirectory(UserDefaultsManager::GetInstance().GetValue(GetSrcArchivePathKey(), qApp->applicationDirPath()));
  QString last_src_path = UserDefaultsManager::GetInstance().GetValue(GetSrcArchivePathKey());
  QString last_src_dir = QFileInfo(last_src_path).absolutePath();
  QString selected_directory =
      dialog.getOpenFileName(this, "Select Zip File", last_src_dir, "All Files (*.*);;Zip Files (*.zip; *.7z)");
  if (selected_directory.isEmpty()) {
    return;
  }
  if (!QFileInfo(selected_directory).isFile()) {
    return;
  }

  src_dir_edit_->setText(selected_directory);
  UserDefaultsManager::GetInstance().SetValue(GetSrcArchivePathKey(), selected_directory);
}
void FileUnzipWidget::OnDstDirBrowse() {
  QFileDialog dialog;
  dialog.setFileMode(QFileDialog::Directory);
  dialog.setOption(QFileDialog::ShowDirsOnly);
  dialog.setDirectory(UserDefaultsManager::GetInstance().GetValue(GetDstArchiveDirKey(), qApp->applicationDirPath()));

  QString selected_directory = dialog.getExistingDirectory();
  if (selected_directory.isEmpty()) {
    return;
  }

  dst_dir_edit_->setText(selected_directory);
  UserDefaultsManager::GetInstance().SetValue(GetDstArchiveDirKey(), selected_directory);
}
void FileUnzipWidget::OnMoveBtnClicked() {
  bool is_src_dir_valid = false;
  QString last_src_dir = UserDefaultsManager::GetInstance().GetValue(GetSrcArchivePathKey());
  if (QFileInfo(last_src_dir).isFile()) {
    is_src_dir_valid = true;
  }
  bool is_dst_dir_valid = false;
  QString last_dst_dir = UserDefaultsManager::GetInstance().GetValue(GetDstArchiveDirKey());
  if (QFileInfo(last_dst_dir).isDir()) {
    is_dst_dir_valid = true;
  }
  if (!(is_src_dir_valid)) {
    return;
  }

  StartMove(last_src_dir, last_dst_dir);
}
void FileUnzipWidget::OnCancelBtnClicked() {
  LOG_TRACE() << "";
  StopMove();
}

void FileUnzipWidget::OnFileUnzipFinished(int exit_code) {
  LOG_TRACE() << "" << exit_code;
  QProgressBar* progress = src_to_dst_progress_;
  if (!progress) {
    return;
  }
  progress->setValue(100);

  QMessageBox::information(this, QWidget::tr("File Move Title"), QWidget::tr("File Move Finished"));
}

void FileUnzipWidget::OnFileUnzipProgress(int percent, qint64 /*process_bytes*/) {
  QProgressBar* progress = src_to_dst_progress_;
  if (!progress) {
    return;
  }
  progress->setValue(percent);
}
void FileUnzipWidget::OnFileUnzipError(int error_code, const QString& err_msg) {
  LOG_ERROR() << "err code: " << error_code << "; err msg: " << err_msg.toStdString();
}

FileUnzipDialog::FileUnzipDialog(QWidget* parent) : QDialog(parent) {
  setWindowFlags(Qt::Dialog | Qt::WindowCloseButtonHint);

  // all
  QVBoxLayout* main_layout = new QVBoxLayout(this);

  QScrollArea* scroll_area = new QScrollArea(this);
  scroll_area->setWidgetResizable(true);
  QWidget* scrollable_widget = new QWidget();
  QVBoxLayout* scrollable_layout = new QVBoxLayout(scrollable_widget);

  FileUnzipWidget* widget1 = new FileUnzipWidget("file_unzip_widget_tag1");
  FileUnzipWidget* widget2 = new FileUnzipWidget("file_unzip_widget_tag2");
  FileUnzipWidget* widget3 = new FileUnzipWidget("file_unzip_widget_tag3");
  FileUnzipWidget* widget4 = new FileUnzipWidget("file_unzip_widget_tag4");
  FileUnzipWidget* widget5 = new FileUnzipWidget("file_unzip_widget_tag5");

  scrollable_layout->addWidget(widget1);
  scrollable_layout->addWidget(widget2);
  scrollable_layout->addWidget(widget3);
  scrollable_layout->addWidget(widget4);
  scrollable_layout->addWidget(widget5);
  scrollable_layout->addStretch();

  scroll_area->setWidget(scrollable_widget);

  main_layout->addWidget(scroll_area);

  setLayout(main_layout);

  setFixedSize(600, 400);
}
