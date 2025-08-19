#pragma once

#include <QLabel>
#include <QMainWindow>
#include <QNetworkAccessManager>
#include <QNetworkReply>
#include <QPushButton>
#include <QTextEdit>

class MainWindow;
class OverlayWidget : public QWidget {
  Q_OBJECT

 public:
  explicit OverlayWidget(MainWindow *main_window);
  ~OverlayWidget();

 protected:
  bool eventFilter(QObject *watched, QEvent *event);

 private:
  MainWindow *main_window_{nullptr};
};

class MainWindow : public QMainWindow {
  Q_OBJECT

 public:
  MainWindow(QWidget *parent = nullptr);
  ~MainWindow();

 public:
  QPoint TextEditGlobalPos();

 protected:
  void closeEvent(QCloseEvent *event) override;

 private:
  void InitMenu();

 private slots:
  void OnButtonClicked();  // Slot for button click
  void OnNetworkFinished(QNetworkReply *reply);

  void OnProcessAction();
  void OnPowerfulProcessAction();

 private:
  QLabel *label_{nullptr};        // Text label to display
  QPushButton *button_{nullptr};  // Button
  QTextEdit *text_edit_{nullptr};

  OverlayWidget *overlay_{nullptr};

  QNetworkAccessManager *manager_{nullptr};
};
