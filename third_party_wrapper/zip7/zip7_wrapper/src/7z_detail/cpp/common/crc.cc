#include "7z_detail/c/7z_crc.h"

static struct CCRCTableInit {
  CCRCTableInit() { CrcGenerateTable(); }
} g_CRCTableInit;
