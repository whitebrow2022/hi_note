#include "zip7_wrapper/zip7_extractor.h"

//
#include "zip7_extractor_impl.h"

BEGIN_NAMESPACE_ZIP7_WRAPPER

Zip7Extractor::Zip7Extractor() {}
Zip7Extractor::~Zip7Extractor() {}

bool Zip7Extractor::ExtractArchive(const std::string& archive_path, const std::string& archive_dir,
                                   Zip7ProgressCallback* callback) {
  bool ret = false;
  err_code_ = kNoZip7ErrorCode;
  err_msg_ = "";
  Zip7ExtractorImpl* impl = new Zip7ExtractorImpl;
  if (impl) {
    CMyComPtr<IFolderArchiveExtractCallback> extract_callback = impl;
    impl->SetProgressCallback(callback);
    ret = impl->ExtractArchive(archive_path, archive_dir);
    if (!ret) {
      err_code_ = impl->GetErrorInfo(err_msg_);
    }
    impl->SetProgressCallback(nullptr);
  }
  return ret;
}

EZip7ErrorCode Zip7Extractor::GetErrorInfo(std::string& err_msg) const {
  err_msg = err_msg_;
  return err_code_;
}

END_NAMESPACE_ZIP7_WRAPPER
