#include "crypto_util.h"

// std
#include <filesystem>
#include <fstream>

// qt
#include <QDesktopServices>
#include <QFileInfo>
#include <QKeyEvent>
#include <QMessageBox>
#include <QMetaObject>
#include <QMetaProperty>
#include <QStandardPaths>
#include <QUrl>

// base
#include "x_plat_lib_name_base/crypto/crypto.h"
#include "x_plat_lib_name_base/log/logger.h"

namespace {
constexpr const int kRsaSignatureLength = 256;
constexpr const int kAesIvLength = 16;
constexpr const int kEncFileLenght = 512 * 1024;

constexpr const char kRsaPubKey[] =
    "-----BEGIN PUBLIC KEY-----\n"
    "MIIBIjANBgkqhkiG9w0BAQEFAAOCAQ8AMIIBCgKCAQEAnt8KIAFwHpBj6Th1maXg\n"
    "GQfkHLLjN4F2nDrWtDlFp5sZH91HYvOpQbVeqsDrZhfG6nlG6Tajkf69hF9PhcLF\n"
    "j6sTJc9HuK6qFKJYMGjQEC+zEfgjzWqaxgs3wSE7aNOLgifLpUVRy43vJiO7xQiL\n"
    "ZulUMy2tLwm9rA2TvZrJRyTj3c7gz4VRpRg6jLk8GLrTq5y9OJ7Ko2Jv+DQ8Wo3z\n"
    "GVxLewUJx8VecYkGOLJvwawlccjvnAj5jk3JIW8QF33d+HOKTEyyoOxXgCs6K0wo\n"
    "z5kCSdrmqqSQcwfbQIUrgrRjbuzSBANJ/Ce7PwiscAW7rl3MNuJU1MIx6VEjRXII\n"
    "swIDAQAB\n"
    "-----END PUBLIC KEY-----";
constexpr const char kAesEncKey[] = "1qck4mmSyJ+YQ10PKzdZ6+J6AuvUAR8TS/7AiIDNyTA=";
}  // namespace

QString CryptoUtil::DecryptAppData() {
  QString qJsonString;
  bool isDecryptSuccess = false;
  std::string dat_file_path = "app.dat";
  do {
    // clang-format off
#if defined(Q_OS_WIN)
      dat_file_path = std::string(R"") + dat_file_path;
#else
  QString homeDir = QStandardPaths::writableLocation(QStandardPaths::HomeLocation);
      dat_file_path = homeDir.toStdString() + "/Downloads/" + dat_file_path;
#endif
    // clang-format on

    std::filesystem::path file_path = std::filesystem::u8path(dat_file_path);
    std::error_code err_code;
    if (!std::filesystem::exists(file_path, err_code)) {
      LOG_ERROR() << "File too small:" << file_path.u8string();
      break;
    }
    // check size
    auto size = std::filesystem::file_size(file_path);
    if (size <= kRsaSignatureLength + kAesIvLength) {
      LOG_ERROR() << "File too small:" << file_path.u8string();
      break;
    }

    // check size
    if (size > kEncFileLenght) {
      LOG_INFO() << "File too large:" << file_path.u8string();
      break;
    }

    // prepare buffer
    std::vector<uint8_t> rawdata(size);

    std::ifstream file_stream;
    file_stream.open(file_path, std::ios::in | std::ios::binary);
    if (!file_stream.is_open()) {
      LOG_ERROR() << "Failed to open file:" << file_path.u8string();
      break;
    }
    file_stream.read(reinterpret_cast<char*>(rawdata.data()), size);

    auto readable_data = X_CRYPTO::XFileDecrypt(rawdata.data(), size, kAesEncKey, kRsaPubKey);

    std::string ret_str(reinterpret_cast<const char*>(readable_data.data()), readable_data.size());

    qJsonString = QString::fromStdString(ret_str);
    LOG_INFO() << " app data: " << ret_str;
    isDecryptSuccess = true;
  } while (false);

  if (!isDecryptSuccess) {
    LOG_ERROR() << "Failed to read file:" << dat_file_path;
  }
  return qJsonString;
}
