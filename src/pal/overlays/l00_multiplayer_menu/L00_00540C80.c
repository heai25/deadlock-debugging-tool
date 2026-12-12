/* cflags: @ee29 -O2 -G8 -fno-strict-aliasing */
#include "common.h"
/* Ported from rac3-decomp's func_L39_00504970 (src/levels/39_multiplayer_menu/L39_005047E8.c, GPL-3.0), the same code in both games. */


s32 func_L00_00540C80(s32 *arg0, s32 arg1, s32 *arg2) {
    s32 r;

    *arg2 = 0;
    if (*arg0 != 0) {
        r = func_L00_00540AF8((u8 *)arg1, (u8 *)(arg0 + 2), *arg0);
        if (r < 0) {
            return -1;
        }
        *arg0 = 0;
        *arg2 = r;
        return 1;
    }
    return 1;
}
