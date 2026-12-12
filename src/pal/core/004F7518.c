#include "common.h"
/* Ported from rac3-decomp's func_003D6A20 (src/frontbin/3D6A20.c, GPL-3.0), the same code in both games. */


void func_004F7518(s32 *p, s32 n) {
    s32 t = *p;
    t = (t + 0x1FFF) & -0x2000;
    *p = t + n;
}
