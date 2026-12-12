/* cflags: @ee29 -O2 -G8 -fno-strict-aliasing */
#include "common.h"
/* Ported from rac3-decomp's func_L39_004DB300 (src/levels/39_multiplayer_menu/L39_004DB168.c, GPL-3.0), the same code in both games. */


typedef s32 (*F_004DB300)(void *, s32, s32);

s32 func_L00_00517600(void *a, s32 *args, F_004DB300 fn) {
    s32 r = 0;
    if (fn != 0) {
        r = fn(a, args[1], args[0]);
    }
    return r;
}
