#include "common.h"
/* Ported from rac3-decomp's func_003E6EA0 (src/frontbin/3E6CB0.c, GPL-3.0), the same code in both games. */


typedef struct { s32 x0; u32 x4; u32 x8; s32 xC; s32 (*x10)(s32, u32); } S_3E1950;
s32 func_005023C8(S_3E1950 *p) {
    u32 i;
    s32 r = 0;
    for (i = p->x8; i <= p->x4; i++) {
        r |= p->x10(p->xC, i) != 0;
    }
    return r;
}
