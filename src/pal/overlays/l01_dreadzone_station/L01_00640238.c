#include "common.h"
/* Ported from rac3-decomp's func_L01_004CADE8 (src/levels/shared/L01_004C6618.c, GPL-3.0), the same code in both games. */


s32 func_L01_00640238(s32 *a0, s32 a1) {
    s32 ret = -1;
    s32 i;
    for (i = 0; i < 64; i++) {
        if (a0[i] == 0) {
            a0[i] = a1;
            ret = i;
            a0[137] = 1;
            a0[136]++;
            a0[i + 64] = 0;
            break;
        }
    }
    return ret;
}
