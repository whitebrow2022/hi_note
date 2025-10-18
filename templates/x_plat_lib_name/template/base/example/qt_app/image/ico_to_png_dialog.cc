#include "ico_to_png_dialog.h"

#include <QFileDialog>
#include <QIcon>
#include <QtWidgets>

// base
#include "x_plat_lib_name_qt_common/common/user_defaults_manager.h"

using X_PLAT_LIB_NAME_QT_COMMON::UserDefaultsManager;

namespace {
constexpr const char kIcoPathKey[] = "ico_path_selected";
constexpr const char kPngDirKey[] = "png_dir_selected";
}  // namespace

IcoToPngDialog::IcoToPngDialog(QWidget* parent) : QDialog(parent) {
  setWindowFlags(Qt::Dialog | Qt::WindowCloseButtonHint);

  // ico path
  ico_path_label_ = new QLabel(QWidget::tr("Ico Or Exe Path:"));
  ico_path_edit_ = new QLineEdit();
  ico_path_edit_->setReadOnly(true);
  ico_path_edit_->setPlaceholderText(QWidget::tr("Ico Or Exe Path"));
  ico_path_btn_ = new QPushButton(QWidget::tr("Browse"));
  QHBoxLayout* icon_path_layout = new QHBoxLayout;
  icon_path_layout->addWidget(ico_path_label_);
  icon_path_layout->addWidget(ico_path_edit_);
  icon_path_layout->addWidget(ico_path_btn_);
  icon_path_layout->setStretch(0, 0);
  icon_path_layout->setStretch(1, 1);
  icon_path_layout->setStretch(2, 0);

  // ico path
  png_dir_label_ = new QLabel(QWidget::tr("Png Dir:"));
  png_dir_edit_ = new QLineEdit();
  png_dir_edit_->setReadOnly(true);
  png_dir_edit_->setPlaceholderText(QWidget::tr("Png Dir"));
  png_dir_btn_ = new QPushButton(QWidget::tr("Browse"));
  QHBoxLayout* png_dir_layout = new QHBoxLayout;
  png_dir_layout->addWidget(png_dir_label_);
  png_dir_layout->addWidget(png_dir_edit_);
  png_dir_layout->addWidget(png_dir_btn_);
  png_dir_layout->setStretch(0, 0);
  png_dir_layout->setStretch(1, 1);
  png_dir_layout->setStretch(2, 0);

  // convert
  convert_btn_ = new QPushButton(QWidget::tr("Do Convert"));
  cancel_btn_ = new QPushButton(QWidget::tr("Cancel Convert"));
  button_box_ = new QDialogButtonBox(Qt::Horizontal);
  button_box_->addButton(cancel_btn_, QDialogButtonBox::ActionRole);
  button_box_->addButton(convert_btn_, QDialogButtonBox::ActionRole);
  QHBoxLayout* bottom_layout = new QHBoxLayout;
  bottom_layout->addStretch();
  bottom_layout->addWidget(button_box_);

  // all
  QVBoxLayout* main_layout = new QVBoxLayout;
  main_layout->addLayout(icon_path_layout);
  main_layout->addLayout(png_dir_layout);
  main_layout->addStretch();
  main_layout->addLayout(bottom_layout);

  setLayout(main_layout);

  setMinimumSize(600, 400);

  // connect
  connect(ico_path_btn_, &QPushButton::clicked, this, &IcoToPngDialog::OnIcoPathBrowse);
  connect(png_dir_btn_, &QPushButton::clicked, this, &IcoToPngDialog::OnPngDirBrowse);
  connect(convert_btn_, &QPushButton::clicked, this, &IcoToPngDialog::OnConvertBtnClicked);

  // set data
  convert_btn_->setEnabled(false);
  bool is_ico_valid = false;
  QString last_ico_path = UserDefaultsManager::GetInstance().GetValue(kIcoPathKey);
  if (QFileInfo(last_ico_path).isFile()) {
    ico_path_edit_->setText(last_ico_path);
    is_ico_valid = true;
  }
  bool is_png_valid = false;
  QString last_png_dir = UserDefaultsManager::GetInstance().GetValue(kPngDirKey);
  if (QFileInfo(last_png_dir).isDir()) {
    png_dir_edit_->setText(last_png_dir);
    is_png_valid = true;
  }
  if (is_ico_valid && is_png_valid) {
    convert_btn_->setEnabled(true);
  }
}

void IcoToPngDialog::OnIcoPathBrowse() {
  QStringList filters;
  filters << "Exe files (*.exe)"
          << "Icon files (*.ico)";
  QFileDialog dialog;
  dialog.setFileMode(QFileDialog::ExistingFile);
  dialog.setNameFilters(filters);

  QString last_file_path = UserDefaultsManager::GetInstance().GetValue(kIcoPathKey, qApp->applicationFilePath());
  QFileInfo last_file_info(last_file_path);
  if (last_file_info.isFile()) {
    dialog.setDirectory(last_file_info.absoluteDir().absolutePath());
    dialog.selectFile(last_file_path);
  }

  if (dialog.exec()) {
    QString selected_file = dialog.selectedFiles().first();
    UserDefaultsManager::GetInstance().SetValue(kIcoPathKey, selected_file);

    ico_path_edit_->setText(selected_file);
  }
  DoCheckSelectedInfo();
}
void IcoToPngDialog::OnPngDirBrowse() {
  QFileDialog dialog;
  dialog.setFileMode(QFileDialog::Directory);
  dialog.setOption(QFileDialog::ShowDirsOnly);
  dialog.setDirectory(UserDefaultsManager::GetInstance().GetValue(kPngDirKey, qApp->applicationDirPath()));

  QString selected_directory = dialog.getExistingDirectory();
  if (selected_directory.isEmpty()) {
    return;
  }

  png_dir_edit_->setText(selected_directory);
  UserDefaultsManager::GetInstance().SetValue(kPngDirKey, selected_directory);
  DoCheckSelectedInfo();
}

void IcoToPngDialog::OnConvertBtnClicked() {
  bool is_ico_valid = false;
  QString last_ico_path = UserDefaultsManager::GetInstance().GetValue(kIcoPathKey);
  QFileInfo ico_file_info(last_ico_path);
  if (ico_file_info.isFile()) {
    is_ico_valid = true;
  }
  bool is_png_valid = false;
  QString last_png_dir = UserDefaultsManager::GetInstance().GetValue(kPngDirKey);
  if (QFileInfo(last_png_dir).isDir()) {
    is_png_valid = true;
  }
  if (!(is_ico_valid && is_png_valid)) {
    return;
  }

  QIcon icon;
  if (ico_file_info.suffix() == "exe") {
    icon = QFileIconProvider().icon(ico_file_info);
  } else {
    icon = QIcon(last_ico_path);
  }
  auto icon_sizes = icon.availableSizes();
  if (icon_sizes.size() > 0) {
    QString icon_path_prefix = QString("%1/%2").arg(last_png_dir).arg(ico_file_info.baseName());
    QString png_path;
    for (const auto& icon_size : icon_sizes) {
      auto pixmap = icon.pixmap(icon_size.width(), icon_size.height());
      png_path = QString("%2_%3x%4.png").arg(icon_path_prefix).arg(icon_size.width()).arg(icon_size.height());
      pixmap.save(png_path);
    }

    bool openRet = false;
    QStringList args;
    auto png_file_name = QFileInfo(png_path).fileName();
#if defined(Q_OS_WIN)
    // Windows Explorer
    args << "/select," << png_file_name;
    openRet = QProcess::startDetached("explorer", args, last_png_dir);
#elif defined(Q_OS_MAC)
    // macOS Finder
    args << "-R" << png_file_name;
    openRet = QProcess::startDetached("open", args, last_png_dir);
#elif defined(Q_OS_LINUX)
    // Linux (depends on the file manager)
    args << png_file_name;
    openRet = QProcess::startDetached("xdg-open", args, last_png_dir);
#else
    qWarning() << "Unsupported OS";
#endif
  }
}

void IcoToPngDialog::DoCheckSelectedInfo() {
  bool is_ico_valid = false;
  QString last_ico_path = UserDefaultsManager::GetInstance().GetValue(kIcoPathKey);
  if (QFileInfo(last_ico_path).isFile()) {
    is_ico_valid = true;
  }
  bool is_png_valid = false;
  QString last_png_dir = UserDefaultsManager::GetInstance().GetValue(kPngDirKey);
  if (QFileInfo(last_png_dir).isDir()) {
    is_png_valid = true;
  }
  if (is_ico_valid && is_png_valid) {
    convert_btn_->setEnabled(true);
  } else {
    convert_btn_->setEnabled(false);
  }
}
