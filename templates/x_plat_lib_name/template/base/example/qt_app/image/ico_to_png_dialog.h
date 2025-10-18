#pragma once

#include <QDialog>

QT_BEGIN_NAMESPACE
class QCheckBox;
class QDialogButtonBox;
class QGroupBox;
class QLabel;
class QLineEdit;
class QPushButton;
class QTimer;
QT_END_NAMESPACE

class IcoToPngDialog : public QDialog {
  Q_OBJECT

 public:
  explicit IcoToPngDialog(QWidget* parent = nullptr);

 private slots:
  void OnIcoPathBrowse();
  void OnPngDirBrowse();
  void OnConvertBtnClicked();

 private:
  void DoCheckSelectedInfo();

 private:
  QLabel* ico_path_label_{nullptr};
  QLineEdit* ico_path_edit_{nullptr};
  QPushButton* ico_path_btn_{nullptr};

  QLabel* png_dir_label_{nullptr};
  QLineEdit* png_dir_edit_{nullptr};
  QPushButton* png_dir_btn_{nullptr};

  QPushButton* convert_btn_{nullptr};
  QPushButton* cancel_btn_{nullptr};
  QDialogButtonBox* button_box_{nullptr};
};
