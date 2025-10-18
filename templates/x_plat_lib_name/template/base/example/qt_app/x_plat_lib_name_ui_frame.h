#pragma once

#include <QMainWindow>

QT_BEGIN_NAMESPACE
namespace Ui {
class XPlatLibNameFrame;
}
QT_END_NAMESPACE

class XPlatLibNameFrame : public QMainWindow {
  Q_OBJECT

 public:
  explicit XPlatLibNameFrame(QWidget *parent = nullptr);
  ~XPlatLibNameFrame() override;

 protected:
  void closeEvent(QCloseEvent *event) override;

 private slots:
  void OnConfirm();
  void OnTray();

  void OnExit();
  void OnAbout();
  void OnOpenLogFolder();

  void OnDecrypt();
  void OnEncrypt();

  void OnHttpGet();
  void OnHttpHead();

  void OnIcoToPng();

  void OnOpenssl();

  void OnFileMove();
  void OnFileCategory();
  void OnFileUnzip();

  void OnHook();
  void OnProtobuf();

  void OnFileZlib();

 private:
  Ui::XPlatLibNameFrame *ui_{nullptr};
};
