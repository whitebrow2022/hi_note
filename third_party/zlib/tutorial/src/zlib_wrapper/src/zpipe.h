#pragma once

// c lib
#include <stdio.h>
#include <string.h>

#if defined(__cplusplus)
extern "C" {
#endif

/* Compress */
int def(FILE *source, FILE *dest, int level);
/* Decompress */
int inf(FILE *source, FILE *dest);

#if defined(__cplusplus)
}
#endif
