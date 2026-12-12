/* cflags: @ee29 -O2 -G8 -fno-strict-aliasing */
#include "common.h"
/* Ported from rac3-decomp's func_L01_003F34E0 (src/levels/shared/L01_003F34E0.c, GPL-3.0), the same code in both games. */


extern u8 D_0022B5D0[];

u8 *func_0043AB10(s32 a0, s32 a1) {
    u8 *p = D_0022B5D0 + a0 * 8448;
    s32 i;
    for (i = 0; i < 48; i++) {
        if (*(s16 *)(p + 134) == a1) {
            return p;
        }
        p += 176;
    }
    return 0;
}
