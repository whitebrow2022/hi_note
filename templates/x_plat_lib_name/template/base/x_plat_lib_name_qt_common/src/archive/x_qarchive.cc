#include "x_plat_lib_name_qt_common/archive/x_qarchive.h"

// stl
#include <memory>

#pragma warning(push)
#pragma warning(disable : 4996)
#include "JlCompress.h"
#pragma warning(pop)

BEGIN_NAMESPACE_X_PLAT_LIB_NAME_QT_COMMON

class XQArchiveImpl {
 public:
  bool Open(const QString& compressed_file_full_path) {
    if (IsRunning()) {
      return false;
    }

    qua_zip_ = std::make_unique<QuaZip>(compressed_file_full_path);
    return qua_zip_->open(QuaZip::mdCreate);
  }
  void Close() {
    if (qua_zip_) {
      qua_zip_->close();
    }
    qua_zip_.reset();
  }
  bool IsRunning() const {
    if (qua_zip_ && qua_zip_->isOpen()) {
      return true;
    }
    return false;
  }

  bool Compress(const QString& file_name, const QString& file_dest) {
    if (qua_zip_ && qua_zip_->isOpen()) {
      return JlCompress::compressFile(qua_zip_.get(), file_name, file_dest);
    }
    return false;
  }

 private:
  std::unique_ptr<QuaZip> qua_zip_;
};

XQArchive::XQArchive() : impl_(new XQArchiveImpl()) {}
XQArchive::~XQArchive() {}

bool XQArchive::Open(const QString& compressed_file_full_path) { return impl_->Open(compressed_file_full_path); }

void XQArchive::Close() { impl_->Close(); }

bool XQArchive::Compress(const QString& file_name, const QString& file_dest) {
  return impl_->Compress(file_name, file_dest);
}

END_NAMESPACE_X_PLAT_LIB_NAME_QT_COMMON
