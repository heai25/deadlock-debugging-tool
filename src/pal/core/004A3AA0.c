#include "common.h"
/* Ported from rac3-decomp's func_003B4688 (src/frontbin/3B4680.c, GPL-3.0), the same code in both games. */


s32 func_004A3AA0(s32 *p) {
    s32 v = 1;
    if (p[3] != 0) {
        if (p[4] != 0) {
            func_0046A500((u8 *)p[3], p[4]);
        }
        v = 2;
    }
    p[0] = v;
    return 1;
}
