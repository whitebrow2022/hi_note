#include "main_window.h"

#include <QVBoxLayout>

MainWindow::MainWindow(QWidget *parent) : QMainWindow(parent) {
  // Set main window size
  setFixedSize(800, 600);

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
}

MainWindow::~MainWindow() {}

void MainWindow::OnButtonClicked() {
  label_->setText("Button clicked!");

  QUrl url("https://jsonplaceholder.typicode.com/posts/1");
  QNetworkRequest request(url);

  manager_->get(request);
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
