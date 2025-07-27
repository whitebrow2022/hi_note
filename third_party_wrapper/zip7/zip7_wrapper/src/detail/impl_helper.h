#pragma once

#include "zip7_wrapper/zip7_wrapper_export.h"

//
#include "7z_detail/cpp/7zip/ui/common/load_codecs.h"
#include "7z_detail/cpp/7zip/ui/common/open_archive.h"
#include "7z_detail/cpp/common/my_string.h"

//
#include "zip7_wrapper/zip7_define.h"

BEGIN_NAMESPACE_ZIP7_WRAPPER

constexpr const char *const kTestString = "T";
constexpr const char *const kExtractString = "-";
constexpr const char *const kSkipString = ".";
constexpr const char *const kReadString = "H";

constexpr const char *const kString_Files = "files";
constexpr const char *const kString_Dirs = "folders";
constexpr const char *const kString_AltStreams = "alternate streams";
constexpr const char *const kString_Streams = "streams";

constexpr const char *const kExtracting = "Extracting archive: ";
constexpr const char *const kTesting = "Testing archive: ";

constexpr const char *const kError = "ERROR: ";
constexpr const char *const kWarning = "WARNING: ";

constexpr const char *const kListing = "Listing archive: ";

constexpr const char *const kEverythingIsOk = "Everything is Ok";
constexpr const char *const kNoFiles = "No files to process";

constexpr const char *const kOpenArchiveMessage = "Open archive: ";
constexpr const char *const kCreatingArchiveMessage = "Creating archive: ";
constexpr const char *const kUpdatingArchiveMessage = "Updating archive: ";
constexpr const char *const kScanningMessage = "Scanning the drive:";

constexpr const wchar_t *const kEmptyFileAlias = L"[Content]";

void Normalize_UString(UString &s);
void Normalize_UString_Path(UString &s);

void GetAttribString(UInt32 wa, bool isDir, bool allAttribs, char *s);
void GetPropName(PROPID propID, const wchar_t *name, AString &nameA, UString &nameU);

ZIP7_WRAPPER::EZip7ErrorCode SetExtractErrorMessage(Int32 opRes, Int32 encrypted, AString &dest);

int Find_FileName_InSortedVector(const UStringVector &fileNames, const UString &name);

void PrintUString(const UString &s, AString &temp);
void Print_UInt64_and_String(AString &s, UInt64 val, const char *name);
HRESULT Print_OpenArchive_Error(const CCodecs *codecs, const CArchiveLink &arcLink);
HRESULT Print_OpenArchive_Props(const CCodecs *codecs, const CArchiveLink &arcLink);
void PrintPropPair_Path(const wchar_t *path);
void PrintPropPair(AString &s, const char *name, UInt64 val);
void PrintPropPair(const char *name, const wchar_t *val, bool multiLine, bool isPath = false);
void PrintArcTypeError(const UString &type, bool isWarning);
void PrintPropNameAndNumber(const char *name, UInt64 val);
void Print_ErrorFormatIndex_Warning(const CCodecs *codecs, const CArc &arc);
void PrintErrorFlags(const char *s, UInt32 errorFlags);
void Print_DirItemsStat(AString &s, const CDirItemsStat &st);
void Print_DirItemsStat2(AString &s, const CDirItemsStat2 &st);
void PrintSize_bytes_Smart(AString &s, UInt64 val);

END_NAMESPACE_ZIP7_WRAPPER
