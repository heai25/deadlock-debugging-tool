/* cflags: @ee29 -O2 -G8 -fno-strict-aliasing */
#include "common.h"
/* Ported from rac3-decomp's func_L39_00648A90 (src/levels/shared/L39_006487E8.c, GPL-3.0), the same code in both games. */


extern s32 func_00512138(s32);

s32 func_L01_00695D18(u8 *a0) {
    s32 r;
    if (a0 == 0) {
        r = 0;
    } else {
        r = func_00512138(*(s32 *)(a0 + 144));
    }
    return r;
}
