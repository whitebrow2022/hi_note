#include "impl_helper.h"

//
#include "7z_detail/cpp/common/int_to_string.h"
#include "7z_detail/cpp/common/my_string.h"
#include "7z_detail/cpp/common/utf_convert.h"
#include "7z_detail/cpp/common/wildcard.h"
#include "7z_detail/cpp/windows/prop_variant.h"

//
#include "7z_detail/cpp/7zip/archive/IArchive.h"
#include "7z_detail/cpp/7zip/ui/common/prop_id_utils.h"

//
#include "7z_detail/cpp/7zip/ui/common/open_archive.h"

//
#include "log/logger.h"

using namespace NWindows;
using namespace NCOM;

BEGIN_NAMESPACE_ZIP7_WRAPPER

constexpr const wchar_t kReplaceChar = '_';

constexpr const char *const kPropIdToName[] = {"0",
                                               "1",
                                               "2",
                                               "Path",
                                               "Name",
                                               "Extension",
                                               "Folder",
                                               "Size",
                                               "Packed Size",
                                               "Attributes",
                                               "Created",
                                               "Accessed",
                                               "Modified",
                                               "Solid",
                                               "Commented",
                                               "Encrypted",
                                               "Split Before",
                                               "Split After",
                                               "Dictionary Size",
                                               "CRC",
                                               "Type",
                                               "Anti",
                                               "Method",
                                               "Host OS",
                                               "File System",
                                               "User",
                                               "Group",
                                               "Block",
                                               "Comment",
                                               "Position",
                                               "Path Prefix",
                                               "Folders",
                                               "Files",
                                               "Version",
                                               "Volume",
                                               "Multivolume",
                                               "Offset",
                                               "Links",
                                               "Blocks",
                                               "Volumes",
                                               "Time Type",
                                               "64-bit",
                                               "Big-endian",
                                               "CPU",
                                               "Physical Size",
                                               "Headers Size",
                                               "Checksum",
                                               "Characteristics",
                                               "Virtual Address",
                                               "ID",
                                               "Short Name",
                                               "Creator Application",
                                               "Sector Size",
                                               "Mode",
                                               "Symbolic Link",
                                               "Error",
                                               "Total Size",
                                               "Free Space",
                                               "Cluster Size",
                                               "Label",
                                               "Local Name",
                                               "Provider",
                                               "NT Security",
                                               "Alternate Stream",
                                               "Aux",
                                               "Deleted",
                                               "Tree",
                                               "SHA-1",
                                               "SHA-256",
                                               "Error Type",
                                               "Errors",
                                               "Errors",
                                               "Warnings",
                                               "Warning",
                                               "Streams",
                                               "Alternate Streams",
                                               "Alternate Streams Size",
                                               "Virtual Size",
                                               "Unpack Size",
                                               "Total Physical Size",
                                               "Volume Index",
                                               "SubType",
                                               "Short Comment",
                                               "Code Page",
                                               "Is not archive type",
                                               "Physical Size can't be detected",
                                               "Zeros Tail Is Allowed",
                                               "Tail Size",
                                               "Embedded Stub Size",
                                               "Link",
                                               "Hard Link",
                                               "iNode",
                                               "Stream ID",
                                               "Read-only",
                                               "Out Name",
                                               "Copy Link",
                                               "ArcFileName",
                                               "IsHash",
                                               "Metadata Changed",
                                               "User ID",
                                               "Group ID",
                                               "Device Major",
                                               "Device Minor",
                                               "Dev Major",
                                               "Dev Minor"};

constexpr const char kEmptyAttribChar = '.';

constexpr const char *const k_ErrorFlagsMessages[] = {"Is not archive",
                                                      "Headers Error",
                                                      "Headers Error in encrypted archive. Wrong password?",
                                                      "Unavailable start of archive",
                                                      "Unconfirmed start of archive",
                                                      "Unexpected end of archive",
                                                      "There are data after the end of archive",
                                                      "Unsupported method",
                                                      "Unsupported feature",
                                                      "Data Error",
                                                      "CRC Error"};

constexpr const char *const kUnsupportedMethod = "Unsupported Method";
constexpr const char *const kCrcFailed = "CRC Failed";
constexpr const char *const kCrcFailedEncrypted = "CRC Failed in encrypted file. Wrong password?";
constexpr const char *const kDataError = "Data Error";
constexpr const char *const kDataErrorEncrypted = "Data Error in encrypted file. Wrong password?";
constexpr const char *const kUnavailableData = "Unavailable data";
constexpr const char *const kUnexpectedEnd = "Unexpected end of data";
constexpr const char *const kDataAfterEnd = "There are some data after the end of the payload data";
constexpr const char *const kIsNotArc = "Is not archive";
constexpr const char *const kHeadersError = "Headers Error";
constexpr const char *const kWrongPassword = "Wrong password";

void Normalize_UString(UString &s) {
  const unsigned len = s.Len();
  wchar_t *d = s.GetBuf();

  bool IsTerminalMode = false;
  if (IsTerminalMode) {
    for (unsigned i = 0; i < len; i++) {
      const wchar_t c = d[i];
      if ((c <= 13 && c >= 7) || c == 0x1b) d[i] = kReplaceChar;
    }
  } else {
    for (unsigned i = 0; i < len; i++) {
      const wchar_t c = d[i];
      if (c == '\n') d[i] = kReplaceChar;
    }
  }
}

void Normalize_UString_Path(UString &s) {
  bool ListPathSeparatorSlash_Def = false;
  bool ListPathSeparatorSlash_Val = false;
  if (ListPathSeparatorSlash_Def) {
#ifdef _WIN32
    if (ListPathSeparatorSlash_Val) {
      s.Replace(L'\\', L'/');
    }
#else
    if (!ListPathSeparatorSlash_Val) {
      s.Replace(L'/', L'\\');
    }
#endif
  }
  Normalize_UString(s);
}

void PrintUString(const UString &s, AString &temp) {
  ConvertUnicodeToUTF8(s, temp);
  LOG_TRACE() << (const char *)temp;
}

void GetAttribString(UInt32 wa, bool isDir, bool allAttribs, char *s) {
  if (isDir) wa |= FILE_ATTRIBUTE_DIRECTORY;
  if (allAttribs) {
    ConvertWinAttribToString(s, wa);
    return;
  }
  s[0] = ((wa & FILE_ATTRIBUTE_DIRECTORY) != 0) ? 'D' : kEmptyAttribChar;
  s[1] = ((wa & FILE_ATTRIBUTE_READONLY) != 0) ? 'R' : kEmptyAttribChar;
  s[2] = ((wa & FILE_ATTRIBUTE_HIDDEN) != 0) ? 'H' : kEmptyAttribChar;
  s[3] = ((wa & FILE_ATTRIBUTE_SYSTEM) != 0) ? 'S' : kEmptyAttribChar;
  s[4] = ((wa & FILE_ATTRIBUTE_ARCHIVE) != 0) ? 'A' : kEmptyAttribChar;
  s[5] = 0;
}

void GetPropName(PROPID propID, const wchar_t *name, AString &nameA, UString &nameU) {
  if (propID < Z7_ARRAY_SIZE(kPropIdToName)) {
    nameA = kPropIdToName[propID];
    return;
  }
  if (name)
    nameU = name;
  else {
    nameA.Empty();
    nameA.Add_UInt32(propID);
  }
}

void Print_UInt64_and_String(AString &s, UInt64 val, const char *name) {
  char temp[32];
  ConvertUInt64ToString(val, temp);
  s += temp;
  s.Add_Space();
  s += name;
}

void PrintPropNameAndNumber(const char *name, UInt64 val) { LOG_TRACE() << name << ": " << val; }

void PrintPropName_and_Eq(PROPID propID) {
  const char *s;
  char temp[16];
  if (propID < Z7_ARRAY_SIZE(kPropIdToName))
    s = kPropIdToName[propID];
  else {
    ConvertUInt32ToString(propID, temp);
    s = temp;
  }
  LOG_TRACE() << s << " = ";
}

void PrintPropNameAndNumber(PROPID propID, UInt64 val) {
  PrintPropName_and_Eq(propID);
  LOG_TRACE() << val;
}

void PrintPropNameAndNumber_Signed(PROPID propID, Int64 val) {
  PrintPropName_and_Eq(propID);
  LOG_TRACE() << val;
}

void UString_Replace_CRLF_to_LF(UString &s) {
  // s.Replace(L"\r\n", L"\n");
  wchar_t *src = s.GetBuf();
  wchar_t *dest = src;
  for (;;) {
    wchar_t c = *src++;
    if (c == 0) break;
    if (c == '\r' && *src == '\n') {
      src++;
      c = '\n';
    }
    *dest++ = c;
  }
  s.ReleaseBuf_SetEnd((unsigned)(size_t)(dest - s.GetBuf()));
}

void PrintPropVal_MultiLine(const wchar_t *val) {
  UString s(val);
  if (s.Find(L'\n') >= 0) {
    LOG_TRACE() << "{";
    UString_Replace_CRLF_to_LF(s);
    UString temp;
    unsigned start = 0;
    for (;;) {
      unsigned size = s.Len() - start;
      if (size == 0) break;
      const int next = s.Find(L'\n', start);
      if (next >= 0) size = (unsigned)next - start;
      temp.SetFrom(s.Ptr() + start, size);
      UString tempU = temp;
      Normalize_UString(tempU);
      LOG_TRACE() << tempU;
      if (next < 0) break;
      start = (unsigned)next + 1;
    }
    LOG_TRACE() << "}";
  } else {
    Normalize_UString(s);
    LOG_TRACE() << s;
  }
}

void PrintPropPair(AString &s, const char *name, UInt64 val) {
  char temp[32];
  ConvertUInt64ToString(val, temp);
  s += name;
  s += ": ";
  s += temp;
}

void PrintPropPair(const char *name, const wchar_t *val, bool multiLine, bool isPath) {
  LOG_TRACE() << name << " = ";
  if (multiLine) {
    PrintPropVal_MultiLine(val);
    return;
  }
  UString s(val);
  if (isPath) {
    Normalize_UString_Path(s);
  } else {
    Normalize_UString(s);
  }
  LOG_TRACE() << s;
}

void PrintPropPair_Path(const wchar_t *path) {
  PrintPropPair("Path", path,
                false,  // multiLine
                true);  // isPath
}

void PrintPropertyPair2(PROPID propID, const wchar_t *name, const CPropVariant &prop) {
  UString s;
  const int levelTopLimit = 9;  // 1ns level
  ConvertPropertyToString2(s, prop, propID, levelTopLimit);
  if (!s.IsEmpty()) {
    AString nameA;
    UString nameU;
    GetPropName(propID, name, nameA, nameU);
    if (!nameA.IsEmpty()) {
      LOG_TRACE() << nameA << " = ";
    } else {
      LOG_TRACE() << nameU << " = ";
    }
    PrintPropVal_MultiLine(s);
  }
}

HRESULT PrintArcProp(IInArchive *archive, PROPID propID, const wchar_t *name) {
  CPropVariant prop;
  RINOK(archive->GetArchiveProperty(propID, &prop))
  PrintPropertyPair2(propID, name, prop);
  return S_OK;
}

void PrintArcTypeError(const UString &type, bool isWarning) {
  LOG_ERROR() << "Open " << (isWarning ? "WARNING" : "ERROR") << ": Cannot open the file as [" << type << "] archive";
}

int Find_FileName_InSortedVector(const UStringVector &fileNames, const UString &name) {
  unsigned left = 0, right = fileNames.Size();
  while (left != right) {
    const unsigned mid = (unsigned)(((size_t)left + (size_t)right) / 2);
    const UString &midVal = fileNames[mid];
    const int comp = CompareFileNames(name, midVal);
    if (comp == 0) return (int)mid;
    if (comp < 0)
      right = mid;
    else
      left = mid + 1;
  }
  return -1;
}

AString GetOpenArcErrorMessage(UInt32 errorFlags) {
  AString s;

  for (unsigned i = 0; i < Z7_ARRAY_SIZE(k_ErrorFlagsMessages); i++) {
    UInt32 f = (1 << i);
    if ((errorFlags & f) == 0) continue;
    const char *m = k_ErrorFlagsMessages[i];
    if (!s.IsEmpty()) s.Add_LF();
    s += m;
    errorFlags &= ~f;
  }

  if (errorFlags != 0) {
    char sz[16];
    sz[0] = '0';
    sz[1] = 'x';
    ConvertUInt32ToHex(errorFlags, sz + 2);
    if (!s.IsEmpty()) s.Add_LF();
    s += sz;
  }

  return s;
}

void PrintErrorFlags(const char *s, UInt32 errorFlags) {
  if (errorFlags == 0) return;
  LOG_ERROR() << s << " " << GetOpenArcErrorMessage(errorFlags);
}

void ErrorInfo_Print(const CArcErrorInfo &er) {
  PrintErrorFlags("ERRORS:", er.GetErrorFlags());
  if (!er.ErrorMessage.IsEmpty()) {
    PrintPropPair("ERROR", er.ErrorMessage, true);
  }
  PrintErrorFlags("WARNINGS:", er.GetWarningFlags());
  if (!er.WarningMessage.IsEmpty()) {
    PrintPropPair("WARNING", er.WarningMessage, true);
  }
}

HRESULT Print_OpenArchive_Props(const CCodecs *codecs, const CArchiveLink &arcLink) {
  FOR_VECTOR(r, arcLink.Arcs) {
    const CArc &arc = arcLink.Arcs[r];
    const CArcErrorInfo &er = arc.ErrorInfo;

    LOG_TRACE() << "--";
    PrintPropPair_Path(arc.Path);
    if (er.ErrorFormatIndex >= 0) {
      if (er.ErrorFormatIndex == arc.FormatIndex) {
        LOG_TRACE() << "Warning: The archive is open with offset";
      } else {
        PrintArcTypeError(codecs->GetFormatNamePtr(er.ErrorFormatIndex), true);
      }
    }
    PrintPropPair("Type", codecs->GetFormatNamePtr(arc.FormatIndex), false);

    ErrorInfo_Print(er);

    Int64 offset = arc.GetGlobalOffset();
    if (offset != 0) {
      PrintPropNameAndNumber_Signed(kpidOffset, offset);
    }
    IInArchive *archive = arc.Archive;
    RINOK(PrintArcProp(archive, kpidPhySize, NULL))
    if (er.TailSize != 0) {
      PrintPropNameAndNumber(kpidTailSize, er.TailSize);
    }
    {
      UInt32 numProps;
      RINOK(archive->GetNumberOfArchiveProperties(&numProps))

      for (UInt32 j = 0; j < numProps; j++) {
        CMyComBSTR name;
        PROPID propID;
        VARTYPE vt;
        RINOK(archive->GetArchivePropertyInfo(j, &name, &propID, &vt))
        RINOK(PrintArcProp(archive, propID, name))
      }
    }

    if (r != arcLink.Arcs.Size() - 1) {
      UInt32 numProps;
      LOG_TRACE() << "----";
      if (archive->GetNumberOfProperties(&numProps) == S_OK) {
        UInt32 mainIndex = arcLink.Arcs[r + 1].SubfileIndex;
        for (UInt32 j = 0; j < numProps; j++) {
          CMyComBSTR name;
          PROPID propID;
          VARTYPE vt;
          RINOK(archive->GetPropertyInfo(j, &name, &propID, &vt))
          CPropVariant prop;
          RINOK(archive->GetProperty(mainIndex, propID, &prop))
          PrintPropertyPair2(propID, name, prop);
        }
      }
    }
  }
  return S_OK;
}

HRESULT Print_OpenArchive_Error(const CCodecs *codecs, const CArchiveLink &arcLink) {
#ifndef Z7_NO_CRYPTO
  if (arcLink.PasswordWasAsked) {
    LOG_TRACE() << "Cannot open encrypted archive. Wrong password?";
  } else
#endif
  {
    if (arcLink.NonOpen_ErrorInfo.ErrorFormatIndex >= 0) {
      UString tempU = arcLink.NonOpen_ArcPath;
      Normalize_UString_Path(tempU);
      LOG_TRACE() << tempU;
      PrintArcTypeError(codecs->Formats[(unsigned)arcLink.NonOpen_ErrorInfo.ErrorFormatIndex].Name, false);
    } else {
      LOG_TRACE() << "Cannot open the file as archive";
    }
  }

  ErrorInfo_Print(arcLink.NonOpen_ErrorInfo);

  return S_OK;
}

ZIP7_WRAPPER::EZip7ErrorCode SetExtractErrorMessage(Int32 opRes, Int32 encrypted, AString &dest) {
  EZip7ErrorCode err_code = kUnknownErrorCode;
  dest.Empty();
  const char *s = NULL;

  switch (opRes) {
    case NArchive::NExtract::NOperationResult::kUnsupportedMethod:
      s = kUnsupportedMethod;
      break;
    case NArchive::NExtract::NOperationResult::kCRCError:
      s = (encrypted ? kCrcFailedEncrypted : kCrcFailed);
      err_code = kCRCErrorCode;
      break;
    case NArchive::NExtract::NOperationResult::kDataError:
      s = (encrypted ? kDataErrorEncrypted : kDataError);
      break;
    case NArchive::NExtract::NOperationResult::kUnavailable:
      s = kUnavailableData;
      break;
    case NArchive::NExtract::NOperationResult::kUnexpectedEnd:
      s = kUnexpectedEnd;
      break;
    case NArchive::NExtract::NOperationResult::kDataAfterEnd:
      s = kDataAfterEnd;
      break;
    case NArchive::NExtract::NOperationResult::kIsNotArc:
      s = kIsNotArc;
      break;
    case NArchive::NExtract::NOperationResult::kHeadersError:
      s = kHeadersError;
      break;
    case NArchive::NExtract::NOperationResult::kWrongPassword:
      s = kWrongPassword;
      break;
    default:
      break;
  }

  dest += kError;
  if (s)
    dest += s;
  else {
    dest += "Error #";
    dest.Add_UInt32((UInt32)opRes);
  }
  return err_code;
}

void Add_Messsage_Pre_ArcType(UString &s, const char *pre, const wchar_t *arcType) {
  s.Add_LF();
  s += pre;
  s += " as [";
  s += arcType;
  s += "] archive";
}

void Print_ErrorFormatIndex_Warning(const CCodecs *codecs, const CArc &arc) {
  const CArcErrorInfo &er = arc.ErrorInfo;

  UString s;
  if (arc.FormatIndex == er.ErrorFormatIndex) {
    s.Add_LF();
    s += "The archive is open with offset";
  } else {
    Add_Messsage_Pre_ArcType(s, "Cannot open the file", codecs->GetFormatNamePtr(er.ErrorFormatIndex));
    Add_Messsage_Pre_ArcType(s, "The file is open", codecs->GetFormatNamePtr(arc.FormatIndex));
  }

  LOG_WARN() << "WARNING: " << arc.Path << ". " << s;
}

void PrintSize_bytes_Smart(AString &s, UInt64 val) {
  Print_UInt64_and_String(s, val, "bytes");

  if (val == 0) return;

  unsigned numBits = 10;
  char c = 'K';
  char temp[4] = {'K', 'i', 'B', 0};
  if (val >= ((UInt64)10 << 30)) {
    numBits = 30;
    c = 'G';
  } else if (val >= ((UInt64)10 << 20)) {
    numBits = 20;
    c = 'M';
  }
  temp[0] = c;
  s += " (";
  Print_UInt64_and_String(s, ((val + ((UInt64)1 << numBits) - 1) >> numBits), temp);
  s.Add_Char(')');
}

void PrintSize_bytes_Smart_comma(AString &s, UInt64 val) {
  if (val == (UInt64)(Int64)-1) return;
  s += ", ";
  PrintSize_bytes_Smart(s, val);
}

void Print_DirItemsStat(AString &s, const CDirItemsStat &st) {
  if (st.NumDirs != 0) {
    Print_UInt64_and_String(s, st.NumDirs, st.NumDirs == 1 ? "folder" : "folders");
    s += ", ";
  }
  Print_UInt64_and_String(s, st.NumFiles, st.NumFiles == 1 ? "file" : "files");
  PrintSize_bytes_Smart_comma(s, st.FilesSize);
  if (st.NumAltStreams != 0) {
    s.Add_LF();
    Print_UInt64_and_String(s, st.NumAltStreams, "alternate streams");
    PrintSize_bytes_Smart_comma(s, st.AltStreamsSize);
  }
}

void Print_DirItemsStat2(AString &s, const CDirItemsStat2 &st) {
  Print_DirItemsStat(s, (CDirItemsStat &)st);
  bool needLF = true;
  if (st.Anti_NumDirs != 0) {
    if (needLF) s.Add_LF();
    needLF = false;
    Print_UInt64_and_String(s, st.Anti_NumDirs, st.Anti_NumDirs == 1 ? "anti-folder" : "anti-folders");
  }
  if (st.Anti_NumFiles != 0) {
    if (needLF)
      s.Add_LF();
    else
      s += ", ";
    needLF = false;
    Print_UInt64_and_String(s, st.Anti_NumFiles, st.Anti_NumFiles == 1 ? "anti-file" : "anti-files");
  }
  if (st.Anti_NumAltStreams != 0) {
    if (needLF)
      s.Add_LF();
    else
      s += ", ";
    needLF = false;
    Print_UInt64_and_String(s, st.Anti_NumAltStreams, "anti-alternate-streams");
  }
}

END_NAMESPACE_ZIP7_WRAPPER
