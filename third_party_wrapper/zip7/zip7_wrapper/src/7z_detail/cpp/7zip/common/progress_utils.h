#pragma once

#include "7z_detail/cpp/7zip/ICoder.h"
#include "7z_detail/cpp/7zip/IProgress.h"
#include "7z_detail/cpp/common/my_com.h"

Z7_CLASS_IMP_COM_1(CLocalProgress, ICompressProgressInfo)
public:
bool SendRatio;
bool SendProgress;

private:
bool _inSizeIsMain;
CMyComPtr<IProgress> _progress;
CMyComPtr<ICompressProgressInfo> _ratioProgress;

public:
UInt64 ProgressOffset;
UInt64 InSize;
UInt64 OutSize;

CLocalProgress();

void Init(IProgress *progress, bool inSizeIsMain);
HRESULT SetCur();
}
;
