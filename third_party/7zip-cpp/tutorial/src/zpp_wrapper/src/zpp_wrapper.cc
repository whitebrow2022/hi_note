#include "zpp_wrapper/zpp_wrapper.h"

// stl
#include <codecvt>
#include <filesystem>
#include <locale>
#include <string>

// 7zpp
#pragma warning(push)
#pragma warning(disable : 4100)
#include "7zpp/7zpp.h"
#pragma warning(pop)

//
#include "spdlog_wrapper/log/logger.h"

namespace {
std::wstring Utf8ToUtf16(const std::string& utf8_str) {
#if defined(WIN32)
  int utf16_str_len =
      ::MultiByteToWideChar(CP_UTF8, 0, utf8_str.c_str(), static_cast<int>(utf8_str.length()), nullptr, 0);
  std::vector<wchar_t> utf16_buff(utf16_str_len + 1, 0);
  ::MultiByteToWideChar(CP_UTF8, 0, utf8_str.c_str(), static_cast<int>(utf8_str.length()), utf16_buff.data(),
                        static_cast<DWORD>(utf16_buff.size() - 1));
  std::wstring utf16_str(utf16_buff.data());
  return utf16_str;
#else
  using convert_t = std::codecvt_utf8<wchar_t>;
  std::wstring_convert<convert_t> converter;
  return converter.from_bytes(utf8_str);
#endif
}
}  // namespace

BEGIN_NAMESPACE_ZPP_WRAPPER

ZPP_WRAPPER_API const char* GetVersion() { return "1.0.0.0"; }

ZPP_WRAPPER_API void Test7zpp(const std::string& src_file, const std::string& working_dir) {
  SevenZip::SevenZipLibrary zip_lib;
  auto ret = zip_lib.Load(SevenZip::TString(L"7z.dll"));
  if (!ret) {
    return;
  }

  std::string archive_full_path_str_no_ext = working_dir + "/tmp_zip";
  std::string archive_full_path_str = archive_full_path_str_no_ext + ".7z";
  std::string dest_dir_str = working_dir + "/tmp_new";
  std::error_code errcode;
  auto archive_fspath = std::filesystem::path(
      std::u8string(reinterpret_cast<const char8_t*>(archive_full_path_str.data()), archive_full_path_str.size()));
  if (std::filesystem::is_regular_file(archive_fspath, errcode)) {
    LOG_INFO() << "remove file: " << archive_full_path_str;
    std::filesystem::remove(archive_fspath);
  }
  auto dest_dir_fspath =
      std::filesystem::path(std::u8string(reinterpret_cast<const char8_t*>(dest_dir_str.data()), dest_dir_str.size()));
  if (std::filesystem::is_directory(dest_dir_fspath, errcode)) {
    LOG_INFO() << "remove dir: " << dest_dir_fspath;
    std::filesystem::remove_all(dest_dir_fspath);
  }

  SevenZip::TString archive_path = Utf8ToUtf16(archive_full_path_str);

  SevenZip::SevenZipCompressor compressor(zip_lib, Utf8ToUtf16(archive_full_path_str_no_ext));
  compressor.AddFile(Utf8ToUtf16(src_file));
  if (compressor.DoCompress()) {
    LOG_INFO() << "compress success, " << src_file << " => " << archive_full_path_str;
  } else {
    LOG_ERROR() << "compress failed, " << src_file << " => " << archive_full_path_str;
  }

  SevenZip::SevenZipExtractor extractor(zip_lib, archive_path);
  if (extractor.ExtractArchive(Utf8ToUtf16(dest_dir_str))) {
    LOG_INFO() << "extract success, " << archive_full_path_str << " => " << dest_dir_str;
  } else {
    LOG_ERROR() << "extract failed, " << archive_full_path_str << " => " << dest_dir_str;
  }
}

END_NAMESPACE_ZPP_WRAPPER
