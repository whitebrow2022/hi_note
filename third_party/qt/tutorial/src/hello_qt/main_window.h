#pragma once

#include <QLabel>
#include <QMainWindow>
#include <QNetworkAccessManager>
#include <QNetworkReply>
#include <QPushButton>
#include <QTextEdit>

class MainWindow : public QMainWindow {
  Q_OBJECT

 public:
  MainWindow(QWidget *parent = nullptr);
  ~MainWindow();

 private slots:
  void OnButtonClicked();  // Slot for button click
  void OnNetworkFinished(QNetworkReply *reply);

 private:
  QLabel *label_{nullptr};        // Text label to display
  QPushButton *button_{nullptr};  // Button
  QTextEdit *text_edit_{nullptr};

  QNetworkAccessManager *manager_{nullptr};
};
