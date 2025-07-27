#include "create_coder.h"

#include "7z_detail/cpp/7zip/common/filter_coder.h"
#include "7z_detail/cpp/7zip/common/register_codec.h"
#include "7z_detail/cpp/windows/defs.h"
#include "7z_detail/cpp/windows/prop_variant.h"

// We use g_ExternalCodecs in other stages.
#ifdef Z7_EXTERNAL_CODECS
/*
extern CExternalCodecs g_ExternalCodecs;
#define CHECK_GLOBAL_CODECS \
    if (!_externalCodecs || !_externalCodecs->IsSet()) _externalCodecs = &g_ExternalCodecs;
*/
#define CHECK_GLOBAL_CODECS
#endif

static const unsigned kNumHashersMax = 32;
extern unsigned g_NumHashers;
unsigned g_NumHashers = 0;
extern const CHasherInfo *g_Hashers[];
const CHasherInfo *g_Hashers[kNumHashersMax];

#ifdef Z7_EXTERNAL_CODECS

static HRESULT ReadNumberOfStreams(ICompressCodecsInfo *codecsInfo, UInt32 index, PROPID propID, UInt32 &res) {
  NWindows::NCOM::CPropVariant prop;
  RINOK(codecsInfo->GetProperty(index, propID, &prop))
  if (prop.vt == VT_EMPTY)
    res = 1;
  else if (prop.vt == VT_UI4)
    res = prop.ulVal;
  else
    return E_INVALIDARG;
  return S_OK;
}

static HRESULT ReadIsAssignedProp(ICompressCodecsInfo *codecsInfo, UInt32 index, PROPID propID, bool &res) {
  NWindows::NCOM::CPropVariant prop;
  RINOK(codecsInfo->GetProperty(index, propID, &prop))
  if (prop.vt == VT_EMPTY)
    res = true;
  else if (prop.vt == VT_BOOL)
    res = VARIANT_BOOLToBool(prop.boolVal);
  else
    return E_INVALIDARG;
  return S_OK;
}

HRESULT CExternalCodecs::Load() {
  Codecs.Clear();
  Hashers.Clear();

  if (GetCodecs) {
    CCodecInfoEx info;

    UString s;
    UInt32 num;
    RINOK(GetCodecs->GetNumMethods(&num))

    for (UInt32 i = 0; i < num; i++) {
      NWindows::NCOM::CPropVariant prop;

      RINOK(GetCodecs->GetProperty(i, NMethodPropID::kID, &prop))
      if (prop.vt != VT_UI8) continue;  // old Interface
      info.Id = prop.uhVal.QuadPart;

      prop.Clear();

      info.Name.Empty();
      RINOK(GetCodecs->GetProperty(i, NMethodPropID::kName, &prop))
      if (prop.vt == VT_BSTR)
        info.Name.SetFromWStr_if_Ascii(prop.bstrVal);
      else if (prop.vt != VT_EMPTY)
        continue;

      RINOK(ReadNumberOfStreams(GetCodecs, i, NMethodPropID::kPackStreams, info.NumStreams)) {
        UInt32 numUnpackStreams = 1;
        RINOK(ReadNumberOfStreams(GetCodecs, i, NMethodPropID::kUnpackStreams, numUnpackStreams))
        if (numUnpackStreams != 1) continue;
      }
      RINOK(ReadIsAssignedProp(GetCodecs, i, NMethodPropID::kEncoderIsAssigned, info.EncoderIsAssigned))
      RINOK(ReadIsAssignedProp(GetCodecs, i, NMethodPropID::kDecoderIsAssigned, info.DecoderIsAssigned))
      RINOK(ReadIsAssignedProp(GetCodecs, i, NMethodPropID::kIsFilter, info.IsFilter))

      Codecs.Add(info);
    }
  }

  if (GetHashers) {
    UInt32 num = GetHashers->GetNumHashers();
    CHasherInfoEx info;

    for (UInt32 i = 0; i < num; i++) {
      NWindows::NCOM::CPropVariant prop;

      RINOK(GetHashers->GetHasherProp(i, NMethodPropID::kID, &prop))
      if (prop.vt != VT_UI8) continue;
      info.Id = prop.uhVal.QuadPart;

      prop.Clear();

      info.Name.Empty();
      RINOK(GetHashers->GetHasherProp(i, NMethodPropID::kName, &prop))
      if (prop.vt == VT_BSTR)
        info.Name.SetFromWStr_if_Ascii(prop.bstrVal);
      else if (prop.vt != VT_EMPTY)
        continue;

      Hashers.Add(info);
    }
  }

  return S_OK;
}

#endif

bool FindHashMethod(DECL_EXTERNAL_CODECS_LOC_VARS const AString &name, CMethodId &methodId) {
  unsigned i;
  for (i = 0; i < g_NumHashers; i++) {
    const CHasherInfo &codec = *g_Hashers[i];
    if (StringsAreEqualNoCase_Ascii(name, codec.Name)) {
      methodId = codec.Id;
      return true;
    }
  }

#ifdef Z7_EXTERNAL_CODECS

  CHECK_GLOBAL_CODECS

  if (_externalCodecs)
    for (i = 0; i < _externalCodecs->Hashers.Size(); i++) {
      const CHasherInfoEx &codec = _externalCodecs->Hashers[i];
      if (StringsAreEqualNoCase_Ascii(name, codec.Name)) {
        methodId = codec.Id;
        return true;
      }
    }

#endif

  return false;
}

void GetHashMethods(DECL_EXTERNAL_CODECS_LOC_VARS CRecordVector<CMethodId> &methods) {
  methods.ClearAndSetSize(g_NumHashers);
  unsigned i;
  for (i = 0; i < g_NumHashers; i++) methods[i] = (*g_Hashers[i]).Id;

#ifdef Z7_EXTERNAL_CODECS

  CHECK_GLOBAL_CODECS

  if (_externalCodecs)
    for (i = 0; i < _externalCodecs->Hashers.Size(); i++) methods.Add(_externalCodecs->Hashers[i].Id);

#endif
}

HRESULT CreateHasher(DECL_EXTERNAL_CODECS_LOC_VARS CMethodId methodId, AString &name, CMyComPtr<IHasher> &hasher) {
  name.Empty();

  unsigned i;
  for (i = 0; i < g_NumHashers; i++) {
    const CHasherInfo &codec = *g_Hashers[i];
    if (codec.Id == methodId) {
      hasher = codec.CreateHasher();
      name = codec.Name;
      break;
    }
  }

#ifdef Z7_EXTERNAL_CODECS

  CHECK_GLOBAL_CODECS

  if (!hasher && _externalCodecs)
    for (i = 0; i < _externalCodecs->Hashers.Size(); i++) {
      const CHasherInfoEx &codec = _externalCodecs->Hashers[i];
      if (codec.Id == methodId) {
        name = codec.Name;
        return _externalCodecs->GetHashers->CreateHasher((UInt32)i, &hasher);
      }
    }

#endif

  return S_OK;
}
