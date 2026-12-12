/* cflags: @ee29 -O2 -G8 -fno-strict-aliasing */
#include "common.h"
/* Ported from rac3-decomp's func_L01_003F2000 (src/levels/shared/L01_003EB9C8.c, GPL-3.0), the same code in both games. */


extern u8 D_004C3550[];

void func_L00_0059A5D8(void) {
    s32 i;
    s32 j;
    u8 *p;
    for (i = 0; i < 8; i++) {
        p = D_004C3550 + i * 128;
        for (j = 7; j >= 0; j--) {
            p[0] = 0;
            p[1] = 0;
            *(s16 *)(p + 0xa) = 0;
            *(s16 *)(p + 0xc) = 0;
            p[0xe] = 0;
            p += 16;
        }
    }
}
