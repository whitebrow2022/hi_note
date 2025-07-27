#pragma once

#include "zip7_wrapper/zip7_wrapper_export.h"

BEGIN_NAMESPACE_ZIP7_WRAPPER

enum EZip7ErrorCode {
  kNoZip7ErrorCode,
  kUnknownErrorCode,
  kCRCErrorCode,
  kNotSetArchiveParamErrorCode,
  kLoadCodecsFailedErrorCode,
  kCantLoadDllErrorCode,
  kCodecsFormatErrorCode,
  kUnsupportedArchiveTypeErrorCode,
  kLoadExternalCodecsFailedErrorCode,
  kHashMethodErrorCode,
  kCantDeleteOutputFileErrorCode,
  kCantCreateFolderErrorCode,
  kCantAutoRenameErrorCode,
  kCantRenameFileErrorCode,
  kCantDeleteOutputDirErrorCode,
  kCantCreateHardLinkErrorCode,
  kCantOpenOutFileErrorCode,
  kCantSetFileLenErrorCode,
  kCantSeekToBeginOfFileErrorCode,
  kDangerousLinkPathWasIgnoredErrorCode,
  kIncorrectPathErrorCode,
  kEmptyLinkErrorCode,
  kCannotFillLinkDataErrorCode,
  kCantCreateSymLinkErrorCode,
  kInternalErrorForSymbolicLinkFileErrorCode,
  kIncorrectReparseStreamErrorCode,
  kUnknownReparseStreamErrorCode,
  kCantDeleteFileErrorCode,
  kCantSetFileAttributeErrorCode,
  kCantOpenInFileErrorCode,
};

END_NAMESPACE_ZIP7_WRAPPER
