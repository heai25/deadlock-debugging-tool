#include "common.h"
/* Ported from rac3-decomp's func_003E6E80 (src/frontbin/3E6CB0.c, GPL-3.0), the same code in both games. */


s32 *func_005023A8(s32 *p, s32 a, s32 b, s32 c, s32 d) {
    p[2] = a;
    p[1] = b;
    p[4] = d;
    p[3] = c;
    p[0] = 0;
    return p;
}
