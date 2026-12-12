#include "common.h"
/* Ported from rac3-decomp's func_L39_005C3E30 (src/levels/shared/L39_005C3E30.c, GPL-3.0), the same code in both games. */


extern void func_00490628(u8 *, u8 *, s32);
void func_L00_00609FA8(u8 *a0) {
    s32 n;
    *(s32 *)(a0 + 416) = 0;
    *(s32 *)(a0 + 428) = *(s32 *)(a0 + 840);
    *(s32 *)(a0 + 444) = *(s32 *)(a0 + 432);
    *(s32 *)(a0 + 432) = 0;
    if (*(s32 *)(a0 + 408) != 0 && a0[1396] == 0) {
        n = (a0[1397] & 0xF) * 2 + 2;
        if (n > 20) {
            n = 20;
        }
        func_00490628(a0, a0 + 1396, n);
    }
}
