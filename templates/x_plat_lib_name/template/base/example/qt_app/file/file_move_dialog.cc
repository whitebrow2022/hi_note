#include "file_move_dialog.h"

#include <QFileDialog>
#include <QIcon>
#include <QtWidgets>

// base
#include "x_plat_lib_name_base/log/logger.h"
#include "x_plat_lib_name_qt_common/common/user_defaults_manager.h"

// app
#include "file_move_worker.h"

using X_PLAT_LIB_NAME_QT_COMMON::UserDefaultsManager;

namespace {
constexpr const char kSrcMoveDirKey[] = "file_move_src_dir_selected";
constexpr const char kDstMoveDirKey[] = "file_move_dst_dir_selected";
}  // namespace

FileMoveDialog::FileMoveDialog(QWidget* parent) : QDialog(parent) {
  setWindowFlags(Qt::Dialog | Qt::WindowCloseButtonHint);

  // src dir
  src_dir_label_ = new QLabel(QWidget::tr("File Move Src Path:"));
  src_dir_edit_ = new QLineEdit();
  src_dir_edit_->setReadOnly(true);
  src_dir_edit_->setPlaceholderText(QWidget::tr("File Move Src Path"));
  src_dir_btn_ = new QPushButton(QWidget::tr("Browse"));
  QHBoxLayout* src_dir_layout = new QHBoxLayout;
  src_dir_layout->addWidget(src_dir_label_);
  src_dir_layout->addWidget(src_dir_edit_);
  src_dir_layout->addWidget(src_dir_btn_);
  src_dir_layout->setStretch(0, 0);
  src_dir_layout->setStretch(1, 1);
  src_dir_layout->setStretch(2, 0);

  // dst dir
  dst_dir_label_ = new QLabel(QWidget::tr("File Move Dst Path:"));
  dst_dir_edit_ = new QLineEdit();
  dst_dir_edit_->setReadOnly(true);
  dst_dir_edit_->setPlaceholderText(QWidget::tr("File Move Dst Path"));
  dst_dir_btn_ = new QPushButton(QWidget::tr("Browse"));
  QHBoxLayout* dst_dir_layout = new QHBoxLayout;
  dst_dir_layout->addWidget(dst_dir_label_);
  dst_dir_layout->addWidget(dst_dir_edit_);
  dst_dir_layout->addWidget(dst_dir_btn_);
  dst_dir_layout->setStretch(0, 0);
  dst_dir_layout->setStretch(1, 1);
  dst_dir_layout->setStretch(2, 0);

  // progress
  QLabel* src_to_dst_label_ = new QLabel(QWidget::tr("Src Path To Dst Path:"));
  src_to_dst_progress_ = new QProgressBar(this);
  src_to_dst_progress_->setRange(0, 100);
  QHBoxLayout* src_to_dst_layout = new QHBoxLayout;
  src_to_dst_layout->addWidget(src_to_dst_label_);
  src_to_dst_layout->addWidget(src_to_dst_progress_);
  QLabel* dst_to_src_label_ = new QLabel(QWidget::tr("Dst Path To Src Path:"));
  dst_to_src_progress_ = new QProgressBar(this);
  dst_to_src_progress_->setRange(0, 100);
  QHBoxLayout* dst_to_src_layout = new QHBoxLayout;
  dst_to_src_layout->addWidget(dst_to_src_label_);
  dst_to_src_layout->addWidget(dst_to_src_progress_);
  QVBoxLayout* progress_layout = new QVBoxLayout;
  progress_layout->addLayout(src_to_dst_layout);
  progress_layout->addLayout(dst_to_src_layout);

  // move
  move_btn_ = new QPushButton(QWidget::tr("Do Move"));
  cancel_btn_ = new QPushButton(QWidget::tr("Cancel Move"));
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

  setMinimumSize(600, 400);

  // connect
  connect(src_dir_btn_, &QPushButton::clicked, this, &FileMoveDialog::OnSrcDirBrowse);
  connect(dst_dir_btn_, &QPushButton::clicked, this, &FileMoveDialog::OnDstDirBrowse);
  connect(move_btn_, &QPushButton::clicked, this, &FileMoveDialog::OnMoveBtnClicked);
  connect(cancel_btn_, &QPushButton::clicked, this, &FileMoveDialog::OnCancelBtnClicked);

  QString last_src_path = UserDefaultsManager::GetInstance().GetValue(kSrcMoveDirKey);
  if (QFileInfo(last_src_path).isDir()) {
    src_dir_edit_->setText(last_src_path);
  }
  QString last_dst_path = UserDefaultsManager::GetInstance().GetValue(kDstMoveDirKey);
  if (QFileInfo(last_dst_path).isDir()) {
    dst_dir_edit_->setText(last_dst_path);
  }
}

void FileMoveDialog::StartMove(const QString& src_dir, const QString& dst_dir) {
  if (!worker_) {
    worker_ = new FileMoveWorker();
    connect(worker_, &FileMoveWorker::FileMoveFinished, this, &FileMoveDialog::OnFileMoveFinished);
    connect(worker_, &FileMoveWorker::FileMoveCanncelled, this, &FileMoveDialog::OnFileMoveCancelled);
    connect(worker_, &FileMoveWorker::FileMoveBegin, this, &FileMoveDialog::OnFileMoveBegin);
    connect(worker_, &FileMoveWorker::FileMoveProgress, this, &FileMoveDialog::OnFileMoveProgress);
    connect(worker_, &FileMoveWorker::FileMoveEnd, this, &FileMoveDialog::OnFileMoveEnd);
  }

  worker_->StartMove(src_dir, dst_dir);
}
void FileMoveDialog::StopMove() {
  if (worker_) {
    worker_->StopMove();
  }
}

void FileMoveDialog::OnSrcDirBrowse() {
  QFileDialog dialog;
  dialog.setFileMode(QFileDialog::Directory);
  dialog.setOption(QFileDialog::ShowDirsOnly);
  dialog.setDirectory(UserDefaultsManager::GetInstance().GetValue(kSrcMoveDirKey, qApp->applicationDirPath()));

  QString selected_directory = dialog.getExistingDirectory();
  if (selected_directory.isEmpty()) {
    return;
  }
  if (!QFileInfo(selected_directory).isDir()) {
    return;
  }

  src_dir_edit_->setText(selected_directory);
  UserDefaultsManager::GetInstance().SetValue(kSrcMoveDirKey, selected_directory);
}
void FileMoveDialog::OnDstDirBrowse() {
  QFileDialog dialog;
  dialog.setFileMode(QFileDialog::Directory);
  dialog.setOption(QFileDialog::ShowDirsOnly);
  dialog.setDirectory(UserDefaultsManager::GetInstance().GetValue(kDstMoveDirKey, qApp->applicationDirPath()));

  QString selected_directory = dialog.getExistingDirectory();
  if (selected_directory.isEmpty()) {
    return;
  }

  dst_dir_edit_->setText(selected_directory);
  UserDefaultsManager::GetInstance().SetValue(kDstMoveDirKey, selected_directory);
}
void FileMoveDialog::OnMoveBtnClicked() {
  bool is_src_dir_valid = false;
  QString last_src_dir = UserDefaultsManager::GetInstance().GetValue(kSrcMoveDirKey);
  if (QFileInfo(last_src_dir).isDir()) {
    is_src_dir_valid = true;
  }
  bool is_dst_dir_valid = false;
  QString last_dst_dir = UserDefaultsManager::GetInstance().GetValue(kDstMoveDirKey);
  if (QFileInfo(last_dst_dir).isDir()) {
    is_dst_dir_valid = true;
  }
  if (!(is_src_dir_valid && is_dst_dir_valid)) {
    return;
  }

  StartMove(last_src_dir, last_dst_dir);
}
void FileMoveDialog::OnCancelBtnClicked() {
  LOG_TRACE() << "";
  StopMove();
}

void FileMoveDialog::OnFileMoveFinished() {
  LOG_TRACE() << "";
  QMessageBox::information(this, QWidget::tr("File Move Title"), QWidget::tr("File Move Finished"));
}
void FileMoveDialog::OnFileMoveCancelled() {
  LOG_TRACE() << "";
  QMessageBox::information(this, QWidget::tr("File Move Title"), QWidget::tr("File Move Cancelled"));
}

void FileMoveDialog::OnFileMoveBegin(const QString& tag) {
  QProgressBar* progress = src_to_dst_progress_;
  if (tag == kDstToSrcTag) {
    progress = dst_to_src_progress_;
  }
  if (!progress) {
    return;
  }
  progress->setValue(0);
}
void FileMoveDialog::OnFileMoveProgress(int curr_file_index, int total_file_count, const QString& tag) {
  QProgressBar* progress = src_to_dst_progress_;
  if (tag == kDstToSrcTag) {
    progress = dst_to_src_progress_;
  }
  if (!progress) {
    return;
  }
  int value = curr_file_index * 100 / total_file_count;
  progress->setValue(value);
}
void FileMoveDialog::OnFileMoveEnd(const QString& tag) {
  QProgressBar* progress = src_to_dst_progress_;
  if (tag == kDstToSrcTag) {
    progress = dst_to_src_progress_;
  }
  if (!progress) {
    return;
  }
  progress->setValue(100);
}
