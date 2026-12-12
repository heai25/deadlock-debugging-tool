/* cflags: @ee29 -O2 -G8 -fno-strict-aliasing */
#include "common.h"
/* Ported from rac3-decomp's func_L39_00554DD8 (src/levels/shared/L39_00554D98.c, GPL-3.0), the same code in both games. */


extern s32 D_003284A0[];

s32 func_00436E98(s32 arg0) {
    s32 *p;
    s32 i;
    p = D_003284A0 + arg0 * 4;
    for (i = 0; i < 4; i++) {
        if (*p == 0) {
            return 0;
        }
        p++;
    }
    return 1;
}
