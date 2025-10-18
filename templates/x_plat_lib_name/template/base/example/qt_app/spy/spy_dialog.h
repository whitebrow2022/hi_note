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
class QTextEdit;
QT_END_NAMESPACE

class SpyDialog : public QDialog {
  Q_OBJECT

 public:
  explicit SpyDialog(QWidget* parent = nullptr);

 protected:
  bool eventFilter(QObject* watched, QEvent* event) override;

  void mousePressEvent(QMouseEvent* event) override;
  void mouseReleaseEvent(QMouseEvent* event) override;
  void mouseMoveEvent(QMouseEvent* event) override;

 private:
  bool is_dragging_{false};
  QTextEdit* output_edit_{nullptr};
  QPushButton* spy_button_{nullptr};
};
