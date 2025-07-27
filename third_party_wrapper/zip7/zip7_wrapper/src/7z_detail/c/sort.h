#pragma once

#include "7z_detail/c/7z_types.h"

EXTERN_C_BEGIN

void HeapSort(UInt32 *p, size_t size);
void HeapSort64(UInt64 *p, size_t size);

/* void HeapSortRef(UInt32 *p, UInt32 *vals, size_t size); */

EXTERN_C_END
