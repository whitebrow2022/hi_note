#pragma once

class FileController {
 public:
  static FileController& GetInstance();

 public:
  void TestFileMove();
  void TestFileCategory();
  void TestFileUnzip();
  void TestFileZlib();

 private:
  FileController();
};
