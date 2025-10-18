#pragma once

#include <QObject>

class Tray : public QObject {
 public:
  static Tray& GetInstance();

 public:
  void Start();
  void Stop();

  void TestTrayIcon();

 public:
  ~Tray();

 private:
  Tray();
};
