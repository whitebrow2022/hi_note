#include "file_category_dialog.h"

#include <QFileDialog>
#include <QIcon>
#include <QtWidgets>

// base
#include "x_plat_lib_name_base/log/logger.h"
#include "x_plat_lib_name_qt_common/common/user_defaults_manager.h"

// app
#include "file_category_worker.h"

using X_PLAT_LIB_NAME_QT_COMMON::UserDefaultsManager;

namespace {
constexpr const char kSrcCategoryDirKey[] = "file_category_src_dir_selected";
constexpr const char kDstCategoryDirKey[] = "file_category_dst_dir_selected";
}  // namespace

FileCategoryDialog::FileCategoryDialog(QWidget* parent) : QDialog(parent) {
  setWindowFlags(Qt::Dialog | Qt::WindowCloseButtonHint);

  // src dir
  src_dir_label_ = new QLabel(QWidget::tr("File Category Src Path:"));
  src_dir_edit_ = new QLineEdit();
  src_dir_edit_->setReadOnly(true);
  src_dir_edit_->setPlaceholderText(QWidget::tr("File Category Src Path"));
  src_dir_btn_ = new QPushButton(QWidget::tr("Browse"));
  QHBoxLayout* src_dir_layout = new QHBoxLayout;
  src_dir_layout->addWidget(src_dir_label_);
  src_dir_layout->addWidget(src_dir_edit_);
  src_dir_layout->addWidget(src_dir_btn_);
  src_dir_layout->setStretch(0, 0);
  src_dir_layout->setStretch(1, 1);
  src_dir_layout->setStretch(2, 0);

  // dst dir
  dst_dir_label_ = new QLabel(QWidget::tr("File Category Dst Path:"));
  dst_dir_edit_ = new QLineEdit();
  dst_dir_edit_->setReadOnly(true);
  dst_dir_edit_->setPlaceholderText(QWidget::tr("File Category Dst Path"));
  dst_dir_btn_ = new QPushButton(QWidget::tr("Browse"));
  QHBoxLayout* dst_dir_layout = new QHBoxLayout;
  dst_dir_layout->addWidget(dst_dir_label_);
  dst_dir_layout->addWidget(dst_dir_edit_);
  dst_dir_layout->addWidget(dst_dir_btn_);
  dst_dir_layout->setStretch(0, 0);
  dst_dir_layout->setStretch(1, 1);
  dst_dir_layout->setStretch(2, 0);

  // progress
  QLabel* src_to_dst_label_ = new QLabel(QWidget::tr("Category Progress:"));
  src_to_dst_progress_ = new QProgressBar(this);
  src_to_dst_progress_->setRange(0, 100);
  QHBoxLayout* src_to_dst_layout = new QHBoxLayout;
  src_to_dst_layout->addWidget(src_to_dst_label_);
  src_to_dst_layout->addWidget(src_to_dst_progress_);
  QVBoxLayout* progress_layout = new QVBoxLayout;
  progress_layout->addLayout(src_to_dst_layout);

  // move
  move_btn_ = new QPushButton(QWidget::tr("Do Category"));
  cancel_btn_ = new QPushButton(QWidget::tr("Cancel Category"));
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
  connect(src_dir_btn_, &QPushButton::clicked, this, &FileCategoryDialog::OnSrcDirBrowse);
  connect(dst_dir_btn_, &QPushButton::clicked, this, &FileCategoryDialog::OnDstDirBrowse);
  connect(move_btn_, &QPushButton::clicked, this, &FileCategoryDialog::OnMoveBtnClicked);
  connect(cancel_btn_, &QPushButton::clicked, this, &FileCategoryDialog::OnCancelBtnClicked);

  QString last_src_path = UserDefaultsManager::GetInstance().GetValue(kSrcCategoryDirKey);
  if (QFileInfo(last_src_path).isDir()) {
    src_dir_edit_->setText(last_src_path);
  }
  QString last_dst_path = UserDefaultsManager::GetInstance().GetValue(kDstCategoryDirKey);
  if (QFileInfo(last_dst_path).isDir()) {
    dst_dir_edit_->setText(last_dst_path);
  }
}

void FileCategoryDialog::StartMove(const QString& src_dir, const QString& dst_dir) {
  if (!worker_) {
    worker_ = new FileCategoryWorker();
    connect(worker_, &FileCategoryWorker::FileCategoryFinished, this, &FileCategoryDialog::OnFileCategoryFinished);
    connect(worker_, &FileCategoryWorker::FileCategoryCanncelled, this, &FileCategoryDialog::OnFileCategoryCancelled);
    connect(worker_, &FileCategoryWorker::FileCategoryBegin, this, &FileCategoryDialog::OnFileCategoryBegin);
    connect(worker_, &FileCategoryWorker::FileCategoryProgress, this, &FileCategoryDialog::OnFileCategoryProgress);
    connect(worker_, &FileCategoryWorker::FileCategoryEnd, this, &FileCategoryDialog::OnFileCategoryEnd);
  }

  worker_->StartMove(src_dir, dst_dir);
}
void FileCategoryDialog::StopMove() {
  if (worker_) {
    worker_->StopMove();
  }
}

void FileCategoryDialog::OnSrcDirBrowse() {
  QFileDialog dialog;
  dialog.setFileMode(QFileDialog::Directory);
  dialog.setOption(QFileDialog::ShowDirsOnly);
  dialog.setDirectory(UserDefaultsManager::GetInstance().GetValue(kSrcCategoryDirKey, qApp->applicationDirPath()));

  QString selected_directory = dialog.getExistingDirectory();
  if (selected_directory.isEmpty()) {
    return;
  }
  if (!QFileInfo(selected_directory).isDir()) {
    return;
  }

  src_dir_edit_->setText(selected_directory);
  UserDefaultsManager::GetInstance().SetValue(kSrcCategoryDirKey, selected_directory);
}
void FileCategoryDialog::OnDstDirBrowse() {
  QFileDialog dialog;
  dialog.setFileMode(QFileDialog::Directory);
  dialog.setOption(QFileDialog::ShowDirsOnly);
  dialog.setDirectory(UserDefaultsManager::GetInstance().GetValue(kDstCategoryDirKey, qApp->applicationDirPath()));

  QString selected_directory = dialog.getExistingDirectory();
  if (selected_directory.isEmpty()) {
    return;
  }

  dst_dir_edit_->setText(selected_directory);
  UserDefaultsManager::GetInstance().SetValue(kDstCategoryDirKey, selected_directory);
}
void FileCategoryDialog::OnMoveBtnClicked() {
  bool is_src_dir_valid = false;
  QString last_src_dir = UserDefaultsManager::GetInstance().GetValue(kSrcCategoryDirKey);
  if (QFileInfo(last_src_dir).isDir()) {
    is_src_dir_valid = true;
  }
  bool is_dst_dir_valid = false;
  QString last_dst_dir = UserDefaultsManager::GetInstance().GetValue(kDstCategoryDirKey);
  if (QFileInfo(last_dst_dir).isDir()) {
    is_dst_dir_valid = true;
  }
  if (!(is_src_dir_valid && is_dst_dir_valid)) {
    return;
  }

  StartMove(last_src_dir, last_dst_dir);
}
void FileCategoryDialog::OnCancelBtnClicked() {
  LOG_TRACE() << "";
  StopMove();
}

void FileCategoryDialog::OnFileCategoryFinished() {
  LOG_TRACE() << "";
  QMessageBox::information(this, QWidget::tr("File Move Title"), QWidget::tr("File Move Finished"));
}
void FileCategoryDialog::OnFileCategoryCancelled() {
  LOG_TRACE() << "";
  QMessageBox::information(this, QWidget::tr("File Move Title"), QWidget::tr("File Move Cancelled"));
}

void FileCategoryDialog::OnFileCategoryBegin(const QString& /*tag*/) {
  QProgressBar* progress = src_to_dst_progress_;
  if (!progress) {
    return;
  }
  progress->setValue(0);
}
void FileCategoryDialog::OnFileCategoryProgress(int curr_file_index, int total_file_count, const QString& /*tag*/) {
  QProgressBar* progress = src_to_dst_progress_;
  if (!progress) {
    return;
  }
  int value = curr_file_index * 100 / total_file_count;
  progress->setValue(value);
}
void FileCategoryDialog::OnFileCategoryEnd(const QString& /*tag*/) {
  QProgressBar* progress = src_to_dst_progress_;
  if (!progress) {
    return;
  }
  progress->setValue(100);
}
