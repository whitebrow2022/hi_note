#pragma once

#include "7z_detail/c/7z_crc.h"
#include "7z_detail/cpp/7zip/IStream.h"
#include "7z_detail/cpp/common/my_com.h"

Z7_CLASS_IMP_NOQIB_1(COutStreamWithCRC, ISequentialOutStream)
CMyComPtr<ISequentialOutStream> _stream;
UInt64 _size;
UInt32 _crc;
bool _calculate;

public:
void SetStream(ISequentialOutStream *stream) { _stream = stream; }
void ReleaseStream() { _stream.Release(); }
void Init(bool calculate = true) {
  _size = 0;
  _calculate = calculate;
  _crc = CRC_INIT_VAL;
}
void EnableCalc(bool calculate) { _calculate = calculate; }
void InitCRC() { _crc = CRC_INIT_VAL; }
UInt64 GetSize() const { return _size; }
UInt32 GetCRC() const { return CRC_GET_DIGEST(_crc); }
}
;
