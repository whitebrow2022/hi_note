#include "main_window.h"

//
#include <Windows.h>

#include <QEvent>
#include <QMenuBar>
#include <QProcess>
#include <QVBoxLayout>

// spdlog
#include "spdlog_wrapper/log/logger.h"

//
#include "qt_wrapper/process/powerful_process_worker.h"
#include "qt_wrapper/process/process_worker.h"

OverlayWidget::OverlayWidget(MainWindow *main_window) : QWidget(nullptr), main_window_(main_window) {
  setObjectName("OverlayWidget");
  main_window_->installEventFilter(this);
  setWindowFlags(Qt::FramelessWindowHint);
  setAttribute(Qt::WA_TranslucentBackground);
  setWindowOpacity(0.1);

  QVBoxLayout *layout = new QVBoxLayout(this);
  QLabel *label_ = new QLabel(this);
  label_->setText("Hello, Qt!");
  label_->setAlignment(Qt::AlignCenter);
  layout->addWidget(label_);
}
OverlayWidget::~OverlayWidget() {}

bool OverlayWidget::eventFilter(QObject *watched, QEvent *event) {
  if (watched == main_window_) {
    auto event_type = event->type();
    if (event_type == QEvent::Move) {
      QMetaObject::invokeMethod(
          this,
          [this]() {
            auto parent_pos = main_window_->TextEditGlobalPos();
            SetWindowPos(reinterpret_cast<HWND>(winId()), nullptr, parent_pos.x(), parent_pos.y(), 0, 0,
                         SWP_NOZORDER | SWP_NOSIZE | SWP_NOACTIVATE);
          },
          Qt::QueuedConnection);
    } else if (event_type == QEvent::Resize) {
      QMetaObject::invokeMethod(
          this,
          [this]() {
            auto overlay_size = QSize(200, 200);
            setMinimumSize(overlay_size);
            setMaximumSize(overlay_size);
            setFixedSize(overlay_size);

            auto parent_pos = main_window_->TextEditGlobalPos();
            SetWindowPos(reinterpret_cast<HWND>(winId()), nullptr, parent_pos.x(), parent_pos.y(), 0, 0,
                         SWP_NOZORDER | SWP_NOSIZE | SWP_NOACTIVATE);
          },
          Qt::QueuedConnection);
    } else if (QEvent::Show == event_type) {
      auto child_hwnd = reinterpret_cast<HWND>(winId());
      auto parent_hwnd = reinterpret_cast<HWND>(main_window_->winId());
      if (GetWindow(child_hwnd, GW_OWNER) != parent_hwnd) {
        SetLastError(0);
        auto ret = SetWindowLongPtr(child_hwnd, GWLP_HWNDPARENT, (LONG_PTR)parent_hwnd);
        auto last_error = GetLastError();
        if (!ret && last_error != ERROR_SUCCESS) {
        }
      }
    } else if (QEvent::Hide == event_type) {
    }
  }
  return QWidget::eventFilter(watched, event);
}

MainWindow::MainWindow(QWidget *parent) : QMainWindow(parent) {
  // Set main window size
  setMinimumSize(800, 600);

  QWidget *central_widget = new QWidget(this);
  this->setCentralWidget(central_widget);

  QVBoxLayout *layout = new QVBoxLayout(central_widget);

  // Configure label
  label_ = new QLabel(central_widget);
  label_->setText("Hello, Qt!");
  label_->setAlignment(Qt::AlignCenter);
  layout->addWidget(label_);

  // Configure button
  button_ = new QPushButton(central_widget);
  button_->setText("Click Me");
  // button_->setVisible(false);
  layout->addWidget(button_);

  text_edit_ = new QTextEdit(central_widget);
  text_edit_->setReadOnly(true);
  layout->addWidget(text_edit_);

  centralWidget()->setLayout(layout);

  connect(button_, &QPushButton::clicked, this, &MainWindow::OnButtonClicked);

  manager_ = new QNetworkAccessManager(this);
  connect(manager_, &QNetworkAccessManager::finished, this, &MainWindow::OnNetworkFinished);

  overlay_ = new OverlayWidget(this);
  overlay_->show();

  InitMenu();
}

MainWindow::~MainWindow() {}

QPoint MainWindow::TextEditGlobalPos() { return text_edit_->mapToGlobal(text_edit_->pos()); }

void MainWindow::closeEvent(QCloseEvent * /*event*/) {
  if (overlay_) {
    overlay_->close();
    overlay_->deleteLater();
    overlay_ = nullptr;
  }
}

void MainWindow::InitMenu() {
  QMenu *process_menu = menuBar()->addMenu("Process");
  {
    QAction *process_action = process_menu->addAction("Process");
    connect(process_action, &QAction::triggered, this, &MainWindow::OnProcessAction);
  }
  {
    QAction *process_action = process_menu->addAction("PowerfulProcess");
    connect(process_action, &QAction::triggered, this, &MainWindow::OnPowerfulProcessAction);
  }
}

void MainWindow::OnButtonClicked() {
  label_->setText("Button clicked!");

  QUrl url("https://jsonplaceholder.typicode.com/posts/1");
  QNetworkRequest request(url);

  manager_->get(request);

  overlay_->setWindowOpacity(1);
}

void MainWindow::OnNetworkFinished(QNetworkReply *reply) {
  if (reply->error() == QNetworkReply::NoError) {
    QString response = reply->readAll();
    text_edit_->setPlainText(response);
  } else {
    text_edit_->setPlainText("Error: " + reply->errorString());
  }
  reply->deleteLater();
}

void MainWindow::OnProcessAction() {
  LOG_TRACE() << "begin:";
  QT_WRAPPER::ProcessWorker *worker = new QT_WRAPPER::ProcessWorker(true);
  QString process_exe_path = R"(C:\Program Files\7-Zip\7z.exe)";
  QStringList args;
  args.append("x");
  args.append(R"(E:\setup\cmake-3.29.0-windows-x86_64.msi)");
  QString dst_dir = R"(E:\setup\tmp)";
  args.append("-o" + dst_dir);
  args.append("-aoa");
  args.append("-bsp1");
  worker->Run(process_exe_path, args);
  LOG_TRACE() << "end";
}

void MainWindow::OnPowerfulProcessAction() {
  LOG_TRACE() << "begin:";
  QT_WRAPPER::PowerfulProcessWorker *worker = new QT_WRAPPER::PowerfulProcessWorker(true);
  QString process_exe_path = R"(C:\Program Files\7-Zip\7z.exe)";
  QStringList args;
  args.append("x");
  args.append(R"(E:\setup\cmake-3.29.0-windows-x86_64.msi)");
  QString dst_dir = R"(E:\setup\tmp)";
  args.append("-o" + dst_dir);
  args.append("-aoa");
  args.append("-bsp1");
  worker->Run(process_exe_path, args);
  LOG_TRACE() << "end";
}
