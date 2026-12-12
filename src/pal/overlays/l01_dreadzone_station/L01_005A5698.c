#include "common.h"
/* Ported from rac3-decomp's func_L01_004566A8 (src/levels/shared/L01_00454728.c, GPL-3.0), the same code in both games. */


extern u8 *D_L01_00222D14;

void func_L01_005A5698(void *item, s32 idx, s32 val) {
    u8 *rec;
    u8 *e;

    if (item != 0) {
        rec = D_L01_00222D14 + idx * 0xE0;
        rec[4]++;
        e = rec + (rec[4] * 8 - 8);
        *(void **)e = item;
        e[5] = val;
        *(u16 *)(e + 6) = 0;
    }
}
