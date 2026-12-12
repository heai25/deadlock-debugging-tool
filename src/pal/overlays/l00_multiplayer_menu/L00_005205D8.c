/* cflags: @ee29 -O2 -G8 -fno-strict-aliasing */
#include "common.h"
/* Ported from rac3-decomp's func_L39_004E42D8 (src/levels/39_multiplayer_menu/L39_004E3B68.c, GPL-3.0), the same code in both games. */


extern s32 func_L00_005212C8(void *, void *, s32);

s32 func_L00_005205D8(void *rng, u8 *to, s32 tlen, u8 *from, s32 flen) {
    s32 i;
    s32 j;
    u8 *p;

    if (rng == 0) {
        return 2;
    }
    if (tlen < flen + 11) {
        return 1;
    }
    p = to + tlen - flen;
    for (i = flen - 1; i >= 0; i--) {
        p[i] = from[i];
    }
    p = to;
    j = tlen - 3 - flen;
    *p++ = 0;
    *p++ = 2;
    func_L00_005212C8(rng, p, j);
    for (i = 0; i < j; i++) {
        if (p[i] == 0) {
            func_L00_005212C8(rng, p + i, 1);
            i--;
        }
    }
    p[j] = 0;
    return 0;
}
