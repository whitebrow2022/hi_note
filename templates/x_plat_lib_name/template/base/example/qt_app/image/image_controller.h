#pragma once

class ImageController {
 public:
  static ImageController& GetInstance();

 public:
  void ConvertIcoToPngs();

 private:
  ImageController();
};
