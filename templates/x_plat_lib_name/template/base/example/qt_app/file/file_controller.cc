#include "file_controller.h"

//
#include <QApplication>
#include <QByteArray>
#include <QDir>
#include <QFile>
#include <QProcess>
#include <QTextStream>

// app headers
#include "file_category_dialog.h"
#include "file_move_dialog.h"
#include "file_unzip_dialog.h"

//
#include "x_plat_lib_name_base/compression/zlib_compression.h"
#include "x_plat_lib_name_base/log/logger.h"

FileController& FileController::GetInstance() {
  static FileController inst;
  return inst;
}

void FileController::TestFileMove() {
  FileMoveDialog dialog;
  dialog.exec();
}

void FileController::TestFileCategory() {
  FileCategoryDialog dialog;
  dialog.exec();
}

void FileController::TestFileUnzip() {
  FileUnzipDialog dialog;
  dialog.exec();
}

void FileController::TestFileZlib() {
  QString original_text = QWidget::tr("Test Zlib File begin:\n");
  for (int i = 0; i < 4096; ++i) {
    original_text.append("K");
  }
  original_text.append("\nend\n");
  QString data_dir = QApplication::applicationDirPath();
  QString origin_file_path = data_dir + QDir::separator() + "origin_zlib.txt";
#if 0
  QString dest_gz_path = origin_file_path + ".gz";
  {
    QFile original_file(origin_file_path);
    original_file.open(QIODevice::WriteOnly | QIODevice::Text);
    QTextStream out(&original_file);
    out << original_text;
    original_file.close();
  }
  {
    QStringList args;
    args << "-h";
    args << origin_file_path;
    QProcess* process = new QProcess();
    QString zip_exe_path = QApplication::applicationDirPath() + QDir::separator() + "minigzip.exe";
    process->start(zip_exe_path, args);
    process->waitForFinished();
    process->deleteLater();
  }
#else
  QString dest_gz_path = origin_file_path + ".gz";
  {
    QFile gz_file(dest_gz_path);
    gz_file.open(QIODevice::WriteOnly | QIODevice::Truncate);
    std::string origin_text_str = original_text.toStdString();
    std::string bin_buffer_str = X_PLAT_LIB_NAME_BASE::ZlibCompress(origin_text_str);
    QByteArray bin_data = QByteArray::fromRawData(bin_buffer_str.data(), (int)bin_buffer_str.size());
    gz_file.write(bin_data);
    gz_file.close();
  }
#endif
  {
    QFile gz_file(dest_gz_path);
    if (!gz_file.open(QIODevice::ReadOnly)) {
      return;
    }
    QByteArray bin_data = gz_file.readAll();
    if (bin_data.isEmpty()) {
      return;
    }
    std::string dest_gz_path_str = dest_gz_path.toStdString();
    LOG_INFO() << "to decompress " << dest_gz_path_str;

    std::string_view gz_sw(bin_data.data(), bin_data.size());
    auto zlib_dec_ret = X_PLAT_LIB_NAME_BASE::ZlibDecompress(gz_sw);
    if (zlib_dec_ret.first) {
      std::string ret_str(zlib_dec_ret.first.get(), zlib_dec_ret.second);
      LOG_INFO() << "decompress " << dest_gz_path.toStdString() << " result: " << ret_str;
    } else {
      LOG_ERROR() << "decompress " << dest_gz_path.toStdString() << " failed";
    }
  }
}

FileController::FileController() {}
