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
class QProgressBar;
QT_END_NAMESPACE

namespace x_plat_lib_name_qt_common {
class Process7zWorker;
}

class FileUnzipWidget : public QWidget {
  Q_OBJECT

 public:
  explicit FileUnzipWidget(const QString& name, QWidget* parent = nullptr);
  ~FileUnzipWidget();

 private:
  void StartMove(const QString& src_dir, const QString& dst_dir);
  void StopMove();

  QString GetSrcArchivePathKey() const;
  QString GetDstArchiveDirKey() const;

 private slots:
  void OnSrcDirBrowse();
  void OnDstDirBrowse();
  void OnMoveBtnClicked();
  void OnCancelBtnClicked();

  void OnFileUnzipFinished(int exit_code);

  void OnFileUnzipProgress(int percent, qint64 process_bytes);
  void OnFileUnzipError(int error_code, const QString& err_msg);

 private:
  QLabel* src_dir_label_{nullptr};
  QLineEdit* src_dir_edit_{nullptr};
  QPushButton* src_dir_btn_{nullptr};

  QLabel* dst_dir_label_{nullptr};
  QLineEdit* dst_dir_edit_{nullptr};
  QPushButton* dst_dir_btn_{nullptr};

  QProgressBar* src_to_dst_progress_{nullptr};
  QProgressBar* dst_to_src_progress_{nullptr};

  QPushButton* move_btn_{nullptr};
  QPushButton* cancel_btn_{nullptr};
  QDialogButtonBox* button_box_{nullptr};

  x_plat_lib_name_qt_common::Process7zWorker* worker_{nullptr};
};

class FileUnzipDialog : public QDialog {
  Q_OBJECT

 public:
  explicit FileUnzipDialog(QWidget* parent = nullptr);
};
