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

class FileMoveWorker;
class FileMoveDialog : public QDialog {
  Q_OBJECT

 public:
  explicit FileMoveDialog(QWidget* parent = nullptr);

 private:
  void StartMove(const QString& src_dir, const QString& dst_dir);
  void StopMove();

 private slots:
  void OnSrcDirBrowse();
  void OnDstDirBrowse();
  void OnMoveBtnClicked();
  void OnCancelBtnClicked();

  void OnFileMoveFinished();
  void OnFileMoveCancelled();

  void OnFileMoveBegin(const QString& tag);
  void OnFileMoveProgress(int curr_file_index, int total_file_count, const QString& tag);
  void OnFileMoveEnd(const QString& tag);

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

  FileMoveWorker* worker_{nullptr};
};
