/* cflags: @ee29 -O2 -G8 -fno-strict-aliasing */
#include "common.h"
/* Ported from rac3-decomp's func_L39_004EC1B8 (src/levels/39_multiplayer_menu/L39_004EC1B8.c, GPL-3.0), the same code in both games. */


extern s32 func_L00_00528550(s32, s32, s32, s32, s32);

s32 func_L00_005284B8(s32 a0, s32 a1, s32 a2, s32 a3, s32 a4, s32 a5) {
    s32 n;
    s32 m;

    n = func_L00_00528550(a0, a1, a3, a4, a5);
    if (n == 0) {
        return 0;
    }
    m = func_L00_00528550(a0, a2, a3, a4, a5 + n);
    if (m == 0) {
        return 0;
    }
    return n + m;
}
