#include "image_controller.h"

#include "ico_to_png_dialog.h"

ImageController& ImageController::GetInstance() {
  static ImageController inst;
  return inst;
}

void ImageController::ConvertIcoToPngs() {
  IcoToPngDialog dialog;
  dialog.exec();
}

ImageController::ImageController() {}
