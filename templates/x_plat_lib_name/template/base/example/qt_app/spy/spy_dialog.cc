#include "spy_dialog.h"

//
#if defined(Q_OS_WINDOWS)
#include <Windows.h>
#endif

//
#include <QFileDialog>
#include <QIcon>
#include <QtWidgets>

//
#include "x_plat_lib_name_base/hook/hook_util.h"
#include "x_plat_lib_name_base/log/logger.h"
#include "x_plat_lib_name_qt_common/json/qjson.h"

//
#include "spy_util.h"

SpyDialog::SpyDialog(QWidget* parent /*= nullptr*/) : QDialog(parent) {
  setWindowFlags(Qt::Dialog | Qt::WindowCloseButtonHint);

  QLabel* tip_label = new QLabel(QWidget::tr("spy tip info"));

  spy_button_ = new QPushButton("spy", this);
  spy_button_->installEventFilter(this);

  output_edit_ = new QTextEdit(this);
  output_edit_->setReadOnly(true);

  QVBoxLayout* main_layout = new QVBoxLayout;
  main_layout->addWidget(tip_label);
  main_layout->addWidget(spy_button_);
  main_layout->addWidget(output_edit_);
  setLayout(main_layout);

  setMinimumSize(600, 400);
}

bool SpyDialog::eventFilter(QObject* watched, QEvent* event) {
  QPushButton* button = qobject_cast<QPushButton*>(watched);
  if (button && button == spy_button_) {
    switch (event->type()) {
      case QEvent::MouseButtonPress: {
        QMouseEvent* mouse_event = static_cast<QMouseEvent*>(event);
        if (mouse_event->button() == Qt::LeftButton) {
          QApplication::setOverrideCursor(Qt::PointingHandCursor);
          is_dragging_ = true;
        }
      } break;
      case QEvent::MouseButtonRelease: {
        QMouseEvent* mouse_event = static_cast<QMouseEvent*>(event);
        if (mouse_event->button() == Qt::LeftButton) {
          is_dragging_ = false;
          QApplication::restoreOverrideCursor();
#if defined(Q_OS_WINDOWS)
          POINT pt;
          GetCursorPos(&pt);
          HWND hwnd = WindowFromPoint(pt);
          auto hook_info = InjectDll(hwnd);
          auto ret = QSafeJson(hook_info).Dump();
          output_edit_->setText(QJsonDocument::fromJson(ret.toUtf8()).toJson(QJsonDocument::Indented));
#endif
        }
      } break;
      case QEvent::MouseMove: {
        QMouseEvent* mouse_event = static_cast<QMouseEvent*>(event);
        if (is_dragging_) {
#if QT_VERSION >= QT_VERSION_CHECK(6, 8, 0)
          QPointF global_pos = mouse_event->globalPosition();
#else
          QPoint global_pos = mouse_event->globalPos();
#endif
          qDebug() << "global pos: " << global_pos;
        }
      } break;
    }
  }
  return QDialog::eventFilter(watched, event);
}

void SpyDialog::mousePressEvent(QMouseEvent* event) { QDialog::mousePressEvent(event); }

void SpyDialog::mouseReleaseEvent(QMouseEvent* event) { QDialog::mouseReleaseEvent(event); }

void SpyDialog::mouseMoveEvent(QMouseEvent* event) { QDialog::mouseMoveEvent(event); }
