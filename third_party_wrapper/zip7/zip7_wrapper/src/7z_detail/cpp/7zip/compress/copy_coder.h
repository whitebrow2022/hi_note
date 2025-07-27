#pragma once

#include "7z_detail/cpp/7zip/ICoder.h"
#include "7z_detail/cpp/common/my_com.h"

namespace NCompress {

Z7_CLASS_IMP_COM_5(CCopyCoder, ICompressCoder, ICompressSetInStream, ISequentialInStream, ICompressSetFinishMode,
                   ICompressGetInStreamProcessedSize)
Byte *_buf;
CMyComPtr<ISequentialInStream> _inStream;

public:
UInt64 TotalSize;

CCopyCoder() : _buf(NULL), TotalSize(0) {}
~CCopyCoder();
};

HRESULT CopyStream(ISequentialInStream *inStream, ISequentialOutStream *outStream, ICompressProgressInfo *progress);
HRESULT CopyStream_ExactSize(ISequentialInStream *inStream, ISequentialOutStream *outStream, UInt64 size,
                             ICompressProgressInfo *progress);
}
