/* cflags: @ee29 -O2 -G8 -fno-strict-aliasing */
#include "common.h"
/* Ported from rac3-decomp's func_003B1400 (src/frontbin/3B11D8.c, GPL-3.0), the same code in both games. */


extern s32 D_002209B0;
s32 func_004F1AD8(s32 *p, s32 b, s32 c) {
    D_002209B0 = 0;
    p[2] = b;
    p[0] = c;
    return 1;
}
