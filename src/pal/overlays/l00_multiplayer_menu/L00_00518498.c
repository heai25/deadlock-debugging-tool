/* cflags: @ee29 -O2 -G8 -fno-strict-aliasing */
#include "common.h"
/* Ported from rac3-decomp's func_L39_004DC198 (src/levels/39_multiplayer_menu/L39_004DB660.c, GPL-3.0), the same code in both games. */


extern s32 func_L00_005212C8(s32, s32, s32);

s32 func_L00_00518498(void *arg0, s32 arg1, s32 arg2, s32 *arg3) {
    *arg3 = func_L00_005212C8(func_L00_00521390(), arg2, arg1);
    return 0;
}
