#pragma once

#include <QMenu>

class QtTrayMenu : public QMenu {
  Q_OBJECT

 public:
  explicit QtTrayMenu(QWidget* parent = nullptr);

 protected:
  void showEvent(QShowEvent* event) override;

 private:
 private slots:
  void OnAboutToShow();
};
