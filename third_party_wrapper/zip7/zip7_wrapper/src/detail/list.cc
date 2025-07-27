#include "list.h"

//
#include "7z_detail/cpp/common/int_to_string.h"
#include "7z_detail/cpp/common/my_com.h"
#include "7z_detail/cpp/common/string_convert.h"
#include "7z_detail/cpp/common/utf_convert.h"

//
#include "7z_detail/cpp/windows/error_msg.h"
#include "7z_detail/cpp/windows/file_dir.h"
#include "7z_detail/cpp/windows/prop_variant.h"
#include "7z_detail/cpp/windows/prop_variant_conv.h"

//
#include "7z_detail/cpp/7zip/ui/common/open_archive.h"
#include "7z_detail/cpp/7zip/ui/common/prop_id_utils.h"

//
#include "detail/impl_helper.h"

//
#include "log/logger.h"

using namespace NWindows;
using namespace NCOM;

bool CensorNode_CheckPath(const NWildcard::CCensorNode &node, const CReadArcItem &item);

BEGIN_NAMESPACE_ZIP7_WRAPPER

enum EAdjustment { kLeft, kCenter, kRight };

struct CFieldInfo {
  PROPID PropID;
  bool IsRawProp;
  UString NameU;
  AString NameA;
  EAdjustment TitleAdjustment;
  EAdjustment TextAdjustment;
  unsigned PrefixSpacesWidth;
  unsigned Width;
};

struct CFieldInfoInit {
  PROPID PropID;
  const char *Name;
  EAdjustment TitleAdjustment;
  EAdjustment TextAdjustment;
  unsigned PrefixSpacesWidth;
  unsigned Width;
};

const CFieldInfoInit kStandardFieldTable[] = {{kpidMTime, "   Date      Time", kLeft, kLeft, 0, 19},
                                              {kpidAttrib, "Attr", kRight, kCenter, 1, 5},
                                              {kpidSize, "Size", kRight, kRight, 1, 12},
                                              {kpidPackSize, "Compressed", kRight, kRight, 1, 12},
                                              {kpidPath, "Name", kLeft, kLeft, 2, 24}};

const unsigned kNumSpacesMax = 32;  // it must be larger than max CFieldInfoInit.Width
const char *g_Spaces = "                                ";

void PrintSpaces(unsigned numSpaces) {
  if (numSpaces > 0 && numSpaces <= kNumSpacesMax) {
    LOG_TRACE() << g_Spaces + (kNumSpacesMax - numSpaces);
  }
}

void PrintSpacesToString(char *dest, unsigned numSpaces) {
  unsigned i;
  for (i = 0; i < numSpaces; i++) dest[i] = ' ';
  dest[i] = 0;
}

void PrintUString(EAdjustment adj, unsigned width, const UString &s, AString &temp) {
  unsigned numSpaces = 0;

  if (width > s.Len()) {
    numSpaces = width - s.Len();
    unsigned numLeftSpaces = 0;
    switch ((int)adj) {
      // case kLeft:   numLeftSpaces = 0; break;
      case kCenter:
        numLeftSpaces = numSpaces / 2;
        break;
      case kRight:
        numLeftSpaces = numSpaces;
        break;
      // case kLeft:
      default:
        break;
    }
    PrintSpaces(numLeftSpaces);
    numSpaces -= numLeftSpaces;
  }

  PrintUString(s, temp);
  PrintSpaces(numSpaces);
}

void PrintString(EAdjustment adj, unsigned width, const char *s) {
  unsigned numSpaces = 0;
  unsigned len = (unsigned)strlen(s);

  if (width > len) {
    numSpaces = width - len;
    unsigned numLeftSpaces = 0;
    switch ((int)adj) {
      // case kLeft:   numLeftSpaces = 0; break;
      case kCenter:
        numLeftSpaces = numSpaces / 2;
        break;
      case kRight:
        numLeftSpaces = numSpaces;
        break;
      // case kLeft:
      default:
        break;
    }
    PrintSpaces(numLeftSpaces);
    numSpaces -= numLeftSpaces;
  }

  LOG_TRACE() << s;
  PrintSpaces(numSpaces);
}

void PrintStringToString(char *dest, EAdjustment adj, unsigned width, const char *textString) {
  unsigned numSpaces = 0;
  unsigned len = (unsigned)strlen(textString);

  if (width > len) {
    numSpaces = width - len;
    unsigned numLeftSpaces = 0;
    switch ((int)adj) {
      // case kLeft:   numLeftSpaces = 0; break;
      case kCenter:
        numLeftSpaces = numSpaces / 2;
        break;
      case kRight:
        numLeftSpaces = numSpaces;
        break;
      // case kLeft:
      default:
        break;
    }
    PrintSpacesToString(dest, numLeftSpaces);
    dest += numLeftSpaces;
    numSpaces -= numLeftSpaces;
  }

  memcpy(dest, textString, len);
  dest += len;
  PrintSpacesToString(dest, numSpaces);
}

struct CListUInt64Def {
  UInt64 Val;
  bool Def;

  CListUInt64Def() : Val(0), Def(false) {}
  void Add(UInt64 v) {
    Val += v;
    Def = true;
  }
  void Add(const CListUInt64Def &v) {
    if (v.Def) Add(v.Val);
  }
};

struct CListFileTimeDef : public CArcTime {
  void Update(const CListFileTimeDef &t) {
    if (t.Def && (!Def || CompareWith(t) < 0)) (*this) = t;
  }
};

struct CListStat {
  CListUInt64Def Size;
  CListUInt64Def PackSize;
  CListFileTimeDef MTime;
  UInt64 NumFiles;

  CListStat() : NumFiles(0) {}
  void Update(const CListStat &st) {
    Size.Add(st.Size);
    PackSize.Add(st.PackSize);
    MTime.Update(st.MTime);
    NumFiles += st.NumFiles;
  }
  void SetSizeDefIfNoFiles() {
    if (NumFiles == 0) Size.Def = true;
  }
};

struct CListStat2 {
  CListStat MainFiles;
  CListStat AltStreams;
  UInt64 NumDirs;

  CListStat2() : NumDirs(0) {}

  void Update(const CListStat2 &st) {
    MainFiles.Update(st.MainFiles);
    AltStreams.Update(st.AltStreams);
    NumDirs += st.NumDirs;
  }
  UInt64 GetNumStreams() const { return MainFiles.NumFiles + AltStreams.NumFiles; }
  CListStat &GetStat(bool altStreamsMode) { return altStreamsMode ? AltStreams : MainFiles; }
};

class CFieldPrinter {
  CObjectVector<CFieldInfo> _fields;

  void AddProp(const wchar_t *name, PROPID propID, bool isRawProp);

 public:
  const CArc *Arc;
  bool TechMode;
  UString FilePath;
  AString TempAString;
  UString TempWString;
  bool IsDir;

  AString LinesString;

  void Clear() {
    _fields.Clear();
    LinesString.Empty();
  }
  void Init(const CFieldInfoInit *standardFieldTable, unsigned numItems);

  HRESULT AddMainProps(IInArchive *archive);
  HRESULT AddRawProps(IArchiveGetRawProps *getRawProps);

  void PrintTitle();
  void PrintTitleLines();
  HRESULT PrintItemInfo(UInt32 index, const CListStat &st);
  void PrintSum(const CListStat &st, UInt64 numDirs, const char *str);
  void PrintSum(const CListStat2 &stat2);
};

void CFieldPrinter::Init(const CFieldInfoInit *standardFieldTable, unsigned numItems) {
  Clear();
  for (unsigned i = 0; i < numItems; i++) {
    CFieldInfo &f = _fields.AddNew();
    const CFieldInfoInit &fii = standardFieldTable[i];
    f.PropID = fii.PropID;
    f.IsRawProp = false;
    f.NameA = fii.Name;
    f.TitleAdjustment = fii.TitleAdjustment;
    f.TextAdjustment = fii.TextAdjustment;
    f.PrefixSpacesWidth = fii.PrefixSpacesWidth;
    f.Width = fii.Width;

    unsigned k;
    for (k = 0; k < fii.PrefixSpacesWidth; k++) LinesString.Add_Space();
    for (k = 0; k < fii.Width; k++) LinesString.Add_Minus();
  }
}

void CFieldPrinter::AddProp(const wchar_t *name, PROPID propID, bool isRawProp) {
  CFieldInfo f;
  f.PropID = propID;
  f.IsRawProp = isRawProp;
  GetPropName(propID, name, f.NameA, f.NameU);
  f.NameU += " = ";
  if (!f.NameA.IsEmpty())
    f.NameA += " = ";
  else {
    const UString &s = f.NameU;
    AString sA;
    unsigned i;
    for (i = 0; i < s.Len(); i++) {
      const wchar_t c = s[i];
      if (c >= 0x80) break;
      sA.Add_Char((char)c);
    }
    if (i == s.Len()) f.NameA = sA;
  }
  _fields.Add(f);
}

HRESULT CFieldPrinter::AddMainProps(IInArchive *archive) {
  UInt32 numProps;
  RINOK(archive->GetNumberOfProperties(&numProps))
  for (UInt32 i = 0; i < numProps; i++) {
    CMyComBSTR name;
    PROPID propID;
    VARTYPE vt;
    RINOK(archive->GetPropertyInfo(i, &name, &propID, &vt))
    AddProp(name, propID, false);
  }
  return S_OK;
}

HRESULT CFieldPrinter::AddRawProps(IArchiveGetRawProps *getRawProps) {
  UInt32 numProps;
  RINOK(getRawProps->GetNumRawProps(&numProps))
  for (UInt32 i = 0; i < numProps; i++) {
    CMyComBSTR name;
    PROPID propID;
    RINOK(getRawProps->GetRawPropInfo(i, &name, &propID))
    AddProp(name, propID, true);
  }
  return S_OK;
}

void CFieldPrinter::PrintTitle() {
  FOR_VECTOR(i, _fields) {
    const CFieldInfo &f = _fields[i];
    PrintSpaces(f.PrefixSpacesWidth);
    PrintString(f.TitleAdjustment, ((f.PropID == kpidPath) ? 0 : f.Width), f.NameA);
  }
}

void CFieldPrinter::PrintTitleLines() { LOG_TRACE() << LinesString; }

void PrintTime(char *dest, const CListFileTimeDef &t, bool showNS) {
  *dest = 0;
  if (t.IsZero()) return;
  int prec = kTimestampPrintLevel_SEC;
  unsigned flags = 0;
  if (showNS)  // techmode
  {
    prec = kTimestampPrintLevel_NTFS;
    if (t.Prec != 0) {
      prec = t.GetNumDigits();
      if (prec < kTimestampPrintLevel_DAY) prec = kTimestampPrintLevel_NTFS;
    }
  } else {
    // we want same default number of characters, so we disable 'Z' marker:
    flags = kTimestampPrintFlags_DisableZ;
  }

  ConvertUtcFileTimeToString2(t.FT, t.Ns100, dest, prec, flags);
}

#ifndef Z7_SFX

#endif

bool IsPropId_for_PathString(UInt32 propId) {
  return (propId == kpidPath
          // || propId == kpidName
          || propId == kpidSymLink || propId == kpidHardLink || propId == kpidCopyLink);
}

HRESULT CFieldPrinter::PrintItemInfo(UInt32 index, const CListStat &st) {
  char temp[128];
  size_t tempPos = 0;

  bool techMode = this->TechMode;
  FOR_VECTOR(i, _fields) {
    const CFieldInfo &f = _fields[i];

    if (!techMode) {
      PrintSpacesToString(temp + tempPos, f.PrefixSpacesWidth);
      tempPos += f.PrefixSpacesWidth;
    }

    if (techMode) {
      if (!f.NameA.IsEmpty())
        LOG_TRACE() << f.NameA;
      else
        LOG_TRACE() << f.NameU;
    }

    if (f.PropID == kpidPath) {
      if (!techMode) {
        LOG_TRACE() << temp;
      }
      TempWString = FilePath;
      Normalize_UString_Path(TempWString);
      PrintUString(TempWString, TempAString);
      continue;
    }

    const unsigned width = f.Width;

    if (f.IsRawProp) {
#ifndef Z7_SFX

      const void *data;
      UInt32 dataSize;
      UInt32 propType;
      RINOK(Arc->GetRawProps->GetRawProp(index, f.PropID, &data, &dataSize, &propType))

      if (dataSize != 0) {
        bool needPrint = true;

        if (f.PropID == kpidNtSecure) {
          if (propType != NPropDataType::kRaw) return E_FAIL;
#ifndef Z7_SFX
          ConvertNtSecureToString((const Byte *)data, dataSize, TempAString);
          LOG_TRACE() << TempAString;
          needPrint = false;
#endif
        } else if (f.PropID == kpidNtReparse) {
          UString s;
          if (ConvertNtReparseToString((const Byte *)data, dataSize, s)) {
            needPrint = false;
            PrintUString(s, TempAString);
          }
        }

        if (needPrint) {
          if (propType != NPropDataType::kRaw) return E_FAIL;

          const UInt32 kMaxDataSize = 64;

          if (dataSize > kMaxDataSize) {
            LOG_TRACE() << "data:" << dataSize;
          } else {
            char hexStr[kMaxDataSize * 2 + 4];
            ConvertDataToHex_Lower(hexStr, (const Byte *)data, dataSize);
            LOG_TRACE() << hexStr;
          }
        }
      }

#endif
    } else {
      CPropVariant prop;
      switch (f.PropID) {
        case kpidSize:
          if (st.Size.Def) prop = st.Size.Val;
          break;
        case kpidPackSize:
          if (st.PackSize.Def) prop = st.PackSize.Val;
          break;
        case kpidMTime: {
          const CListFileTimeDef &mtime = st.MTime;
          if (mtime.Def) prop.SetAsTimeFrom_FT_Prec_Ns100(mtime.FT, mtime.Prec, mtime.Ns100);
          break;
        }
        default:
          RINOK(Arc->Archive->GetProperty(index, f.PropID, &prop))
      }
      if (f.PropID == kpidAttrib && (prop.vt == VT_EMPTY || prop.vt == VT_UI4)) {
        GetAttribString((prop.vt == VT_EMPTY) ? 0 : prop.ulVal, IsDir, techMode, temp + tempPos);
        if (techMode)
          LOG_TRACE() << temp + tempPos;
        else
          tempPos += strlen(temp + tempPos);
      } else if (prop.vt == VT_EMPTY) {
        if (!techMode) {
          PrintSpacesToString(temp + tempPos, width);
          tempPos += width;
        }
      } else if (prop.vt == VT_FILETIME) {
        CListFileTimeDef t;
        t.Set_From_Prop(prop);
        PrintTime(temp + tempPos, t, techMode);
        if (techMode)
          LOG_TRACE() << temp + tempPos;
        else {
          size_t len = strlen(temp + tempPos);
          tempPos += len;
          if (len < (unsigned)f.Width) {
            len = f.Width - len;
            PrintSpacesToString(temp + tempPos, (unsigned)len);
            tempPos += len;
          }
        }
      } else if (prop.vt == VT_BSTR) {
        TempWString.SetFromBstr(prop.bstrVal);
        // do we need multi-line support here ?
        if (IsPropId_for_PathString(f.PropID))
          Normalize_UString_Path(TempWString);
        else
          Normalize_UString(TempWString);
        if (techMode)
          PrintUString(TempWString, TempAString);
        else
          PrintUString(f.TextAdjustment, width, TempWString, TempAString);
      } else {
        char s[64];
        ConvertPropertyToShortString2(s, prop, f.PropID);
        if (techMode)
          LOG_TRACE() << s;
        else {
          PrintStringToString(temp + tempPos, f.TextAdjustment, width, s);
          tempPos += strlen(temp + tempPos);
        }
      }
    }
  }
  return S_OK;
}

void PrintNumber(EAdjustment adj, unsigned width, const CListUInt64Def &value) {
  char s[32];
  s[0] = 0;
  if (value.Def) ConvertUInt64ToString(value.Val, s);
  PrintString(adj, width, s);
}

void CFieldPrinter::PrintSum(const CListStat &st, UInt64 numDirs, const char *str) {
  FOR_VECTOR(i, _fields) {
    const CFieldInfo &f = _fields[i];
    PrintSpaces(f.PrefixSpacesWidth);
    if (f.PropID == kpidSize)
      PrintNumber(f.TextAdjustment, f.Width, st.Size);
    else if (f.PropID == kpidPackSize)
      PrintNumber(f.TextAdjustment, f.Width, st.PackSize);
    else if (f.PropID == kpidMTime) {
      char s[64];
      s[0] = 0;
      if (st.MTime.Def) PrintTime(s, st.MTime, false);  // showNS
      PrintString(f.TextAdjustment, f.Width, s);
    } else if (f.PropID == kpidPath) {
      AString s;
      Print_UInt64_and_String(s, st.NumFiles, str);
      if (numDirs != 0) {
        s += ", ";
        Print_UInt64_and_String(s, numDirs, kString_Dirs);
      }
      PrintString(f.TextAdjustment, 0, s);
    } else
      PrintString(f.TextAdjustment, f.Width, "");
  }
}

void CFieldPrinter::PrintSum(const CListStat2 &stat2) {
  PrintSum(stat2.MainFiles, stat2.NumDirs, kString_Files);
  if (stat2.AltStreams.NumFiles != 0) {
    PrintSum(stat2.AltStreams, 0, kString_AltStreams);
    CListStat st = stat2.MainFiles;
    st.Update(stat2.AltStreams);
    PrintSum(st, 0, kString_Streams);
  }
}

HRESULT GetUInt64Value(IInArchive *archive, UInt32 index, PROPID propID, CListUInt64Def &value) {
  value.Val = 0;
  value.Def = false;
  CPropVariant prop;
  RINOK(archive->GetProperty(index, propID, &prop))
  value.Def = ConvertPropVariantToUInt64(prop, value.Val);
  return S_OK;
}

HRESULT GetItemMTime(IInArchive *archive, UInt32 index, CListFileTimeDef &t) {
  /* maybe we could call CArc::GetItemMTime(UInt32 index, CArcTime &ft, bool &defined) here
     that can set default timestamp, if not defined */
  t.Clear();
  // t.Def = false;
  CPropVariant prop;
  RINOK(archive->GetProperty(index, kpidMTime, &prop))
  if (prop.vt == VT_FILETIME)
    t.Set_From_Prop(prop);
  else if (prop.vt != VT_EMPTY)
    return E_FAIL;
  return S_OK;
}

HRESULT ListArchives(const ListOptions &listOptions, CCodecs *codecs, const CObjectVector<COpenType> &types,
                     const CIntVector &excludedFormats, bool stdInMode, UStringVector &arcPaths,
                     UStringVector &arcPathsFull, bool processAltStreams, bool showAltStreams,
                     const NWildcard::CCensorNode &wildcardCensor, bool enableHeaders, bool techMode,
#ifndef Z7_SFX
                     const CObjectVector<CProperty> *props,
#endif
                     UInt64 &numErrors, UInt64 &numWarnings, IOpenCallbackUI *callback) {
  bool allFilesAreAllowed = wildcardCensor.AreAllAllowed();

  numErrors = 0;
  numWarnings = 0;

  CFieldPrinter fp;
  if (!techMode) fp.Init(kStandardFieldTable, Z7_ARRAY_SIZE(kStandardFieldTable));

  CListStat2 stat2total;

  CBoolArr skipArcs(arcPaths.Size());
  unsigned arcIndex;
  for (arcIndex = 0; arcIndex < arcPaths.Size(); arcIndex++) skipArcs[arcIndex] = false;
  UInt64 numVolumes = 0;
  UInt64 numArcs = 0;
  UInt64 totalArcSizes = 0;

  HRESULT lastError = 0;

  for (arcIndex = 0; arcIndex < arcPaths.Size(); arcIndex++) {
    if (skipArcs[arcIndex]) continue;
    const UString &arcPath = arcPaths[arcIndex];
    UInt64 arcPackSize = 0;

    if (!stdInMode) {
      NFile::NFind::CFileInfo fi;
      if (!fi.Find_FollowLink(us2fs(arcPath))) {
        DWORD errorCode = GetLastError();
        if (errorCode == 0) errorCode = ERROR_FILE_NOT_FOUND;
        lastError = HRESULT_FROM_WIN32(errorCode);
        LOG_TRACE() << arcPath;
        numErrors++;
        continue;
      }
      if (fi.IsDir()) {
        LOG_TRACE() << arcPath;
        numErrors++;
        continue;
      }
      arcPackSize = fi.Size;
      totalArcSizes += arcPackSize;
    }

    CArchiveLink arcLink;

    COpenOptions options;
#ifndef Z7_SFX
    options.props = props;
#endif
    options.codecs = codecs;
    options.types = &types;
    options.excludedFormats = &excludedFormats;
    options.stdInMode = stdInMode;
    options.stream = NULL;
    options.filePath = arcPath;

    if (enableHeaders) {
      LOG_TRACE() << kListing << " " << arcPath;
    }

    HRESULT result = arcLink.Open_Strict(options, callback);

    if (result != S_OK) {
      if (result == E_ABORT) return result;
      if (result != S_FALSE) lastError = result;
      LOG_TRACE() << kError << arcPath;
      if (result == S_FALSE) {
        Print_OpenArchive_Error(codecs, arcLink);
      } else {
        LOG_TRACE() << "opening : ";
        if (result == E_OUTOFMEMORY)
          LOG_TRACE() << "Can't allocate required memory";
        else
          LOG_TRACE() << NError::MyFormatMessage(result);
      }
      numErrors++;
      continue;
    }

    {
      FOR_VECTOR(r, arcLink.Arcs) {
        const CArcErrorInfo &arc = arcLink.Arcs[r].ErrorInfo;
        if (!arc.WarningMessage.IsEmpty()) numWarnings++;
        if (arc.AreThereWarnings()) numWarnings++;
        if (arc.ErrorFormatIndex >= 0) numWarnings++;
        if (arc.AreThereErrors()) {
          numErrors++;
          // break;
        }
        if (!arc.ErrorMessage.IsEmpty()) numErrors++;
      }
    }

    numArcs++;
    numVolumes++;

    if (!stdInMode) {
      numVolumes += arcLink.VolumePaths.Size();
      totalArcSizes += arcLink.VolumesSize;
      FOR_VECTOR(v, arcLink.VolumePaths) {
        int index = Find_FileName_InSortedVector(arcPathsFull, arcLink.VolumePaths[v]);
        if (index >= 0 && (unsigned)index > arcIndex) skipArcs[(unsigned)index] = true;
      }
    }

    if (enableHeaders) {
      RINOK(Print_OpenArchive_Props(codecs, arcLink))
      if (techMode) LOG_TRACE() << "----------\n";
    }

    if (enableHeaders && !techMode) {
      fp.PrintTitle();
      fp.PrintTitleLines();
    }

    const CArc &arc = arcLink.Arcs.Back();
    fp.Arc = &arc;
    fp.TechMode = techMode;
    IInArchive *archive = arc.Archive;
    if (techMode) {
      fp.Clear();
      RINOK(fp.AddMainProps(archive))
      if (arc.GetRawProps) {
        RINOK(fp.AddRawProps(arc.GetRawProps))
      }
    }

    CListStat2 stat2;

    UInt32 numItems;
    RINOK(archive->GetNumberOfItems(&numItems))

    CReadArcItem item;
    UStringVector pathParts;

    for (UInt32 i = 0; i < numItems; i++) {
      if (callback->Open_CheckBreak() != S_OK) {
        return E_ABORT;
      }

      HRESULT res = arc.GetItem_Path2(i, fp.FilePath);

      if (stdInMode && res == E_INVALIDARG) break;
      RINOK(res)

      if (arc.Ask_Aux) {
        bool isAux;
        RINOK(Archive_IsItem_Aux(archive, i, isAux))
        if (isAux) continue;
      }

      bool isAltStream = false;
      if (arc.Ask_AltStream) {
        RINOK(Archive_IsItem_AltStream(archive, i, isAltStream))
        if (isAltStream && !processAltStreams) continue;
      }

      RINOK(Archive_IsItem_Dir(archive, i, fp.IsDir))

      if (fp.IsDir ? listOptions.ExcludeDirItems : listOptions.ExcludeFileItems) continue;

      if (!allFilesAreAllowed) {
        if (isAltStream) {
          RINOK(arc.GetItem(i, item))
          if (!CensorNode_CheckPath(wildcardCensor, item)) continue;
        } else {
          SplitPathToParts(fp.FilePath, pathParts);
          bool include;
          if (!wildcardCensor.CheckPathVect(pathParts, !fp.IsDir, include)) continue;
          if (!include) continue;
        }
      }

      CListStat st;

      RINOK(GetUInt64Value(archive, i, kpidSize, st.Size))
      RINOK(GetUInt64Value(archive, i, kpidPackSize, st.PackSize))
      RINOK(GetItemMTime(archive, i, st.MTime))

      if (fp.IsDir)
        stat2.NumDirs++;
      else
        st.NumFiles = 1;
      stat2.GetStat(isAltStream).Update(st);

      if (isAltStream && !showAltStreams) continue;
      RINOK(fp.PrintItemInfo(i, st))

      LOG_TRACE() << fp.FilePath << "size: " << st.Size.Val << ", time: " << st.MTime.FT;
    }

    UInt64 numStreams = stat2.GetNumStreams();
    if (!stdInMode && !stat2.MainFiles.PackSize.Def && !stat2.AltStreams.PackSize.Def) {
      if (arcLink.VolumePaths.Size() != 0) arcPackSize += arcLink.VolumesSize;
      stat2.MainFiles.PackSize.Add((numStreams == 0) ? 0 : arcPackSize);
    }

    stat2.MainFiles.SetSizeDefIfNoFiles();
    stat2.AltStreams.SetSizeDefIfNoFiles();

    if (enableHeaders && !techMode) {
      fp.PrintTitleLines();
      fp.PrintSum(stat2);

      LOG_TRACE() << stat2.MainFiles.MTime.FT << " " << stat2.MainFiles.Size.Val << " " << stat2.MainFiles.NumFiles
                  << " files, " << stat2.NumDirs << " folders";
    }

    if (enableHeaders) {
      if (arcLink.NonOpen_ErrorInfo.ErrorFormatIndex >= 0) {
        LOG_TRACE() << "----------";
        PrintPropPair_Path(arcLink.NonOpen_ArcPath);
        PrintArcTypeError(codecs->Formats[(unsigned)arcLink.NonOpen_ErrorInfo.ErrorFormatIndex].Name, false);
      }
    }

    stat2total.Update(stat2);
  }

  if (enableHeaders && !techMode && (arcPaths.Size() > 1 || numVolumes > 1)) {
    fp.PrintTitleLines();
    fp.PrintSum(stat2total);
    PrintPropNameAndNumber("Archives", numArcs);
    PrintPropNameAndNumber("Volumes", numVolumes);
    PrintPropNameAndNumber("Total archives size", totalArcSizes);
  }

  if (numErrors == 1 && lastError != 0) return lastError;

  return S_OK;
}

END_NAMESPACE_ZIP7_WRAPPER
