/* cflags: @ee29 -O2 -G8 -fno-strict-aliasing */
#include "common.h"
/* Ported from rac3-decomp's func_L39_00517FB8 (src/levels/39_multiplayer_menu/L39_00517F48.c, GPL-3.0), the same code in both games. */


extern s32 func_L00_00554168(s32, s32 *, s32);
extern s32 func_L00_00554258(s32, s32 *, s32);
s32 func_L00_005542C8(s32 a0, s32 a1, s32 a2, s32 a3, s32 a4) {
    s32 buf[3];
    s32 r;
    buf[0] = a2; buf[1] = a3; buf[2] = a4;
    if (a1 == 0) {
        r = func_L00_00554168(a0, buf, 3);
        if (r != 0) return r;
    } else if (a1 == 1) {
        r = func_L00_00554258(a0, buf, 3);
        if (r != 0) return r;
    } else {
        return 2;
    }
    return 0;
}
