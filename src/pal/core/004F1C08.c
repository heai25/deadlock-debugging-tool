#include "common.h"
/* Ported from rac3-decomp's func_003B1530 (src/frontbin/3B11D8.c, GPL-3.0), the same code in both games. */


typedef struct { s32 f0; s32 f4; s32 f8; } S_ABF88;
s32 func_004F1C08(S_ABF88 *p, s32 a1) {
    s32 t = p->f8 * 0x10 + 0x10;
    s32 addr = (p->f4 + t) & 0xFFFFFFF;
    if (a1 == addr) {
        return 0;
    }
    return (u32)(a1 - p->f0) >> 11;
}
