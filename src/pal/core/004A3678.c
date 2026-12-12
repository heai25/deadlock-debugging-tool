#include "common.h"
/* Ported from rac3-decomp's func_003B4280 (src/frontbin/3B4258.c, GPL-3.0), the same code in both games. */


extern s32 func_0045F378(s32, s32);
s32 func_004A3678(u8 *p, s32 a, s32 b) {
    s32 r = func_0045F378(a, b);
    *(s32 *)(p + 8) = r;
    return r != 0;
}
