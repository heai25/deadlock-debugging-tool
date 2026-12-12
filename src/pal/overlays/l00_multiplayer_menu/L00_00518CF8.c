/* cflags: @ee29 -O2 -G8 -fno-strict-aliasing */
#include "common.h"
/* Ported from rac3-decomp's func_L39_004DC9F8 (src/levels/39_multiplayer_menu/L39_004DB660.c, GPL-3.0), the same code in both games. */


s32 func_L00_00518CF8(s32 *a0, s32 a1, s32 *a2) {
    s32 ret = 0;
    if (a1 == 1) {
        *a2 = ((s32 *)a0[7])[5];
    } else if (a1 == 11) {
        *a2 = ((s32 *)((s32 **)a0[7])[0])[2];
    } else {
        ret = 0x2722;
    }
    return ret;
}
