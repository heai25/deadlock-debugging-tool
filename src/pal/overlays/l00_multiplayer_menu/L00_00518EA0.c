/* cflags: @ee29 -O2 -G8 -fno-strict-aliasing */
#include "common.h"
/* Ported from rac3-decomp's func_L39_004DCBA0 (src/levels/39_multiplayer_menu/L39_004DB660.c, GPL-3.0), the same code in both games. */


s32 func_L00_00518EA0(void *a0, s32 a1) {
    s32 ret = 0;
    if (a1 != 1 && a1 != 5 && a1 != 6 && a1 != 8 && a1 != 7) {
        ret = 0x2722;
    }
    return ret;
}
