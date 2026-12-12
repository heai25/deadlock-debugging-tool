/* cflags: @ee29 -O2 -G8 -fno-strict-aliasing */
#include "common.h"
/* Ported from rac3-decomp's func_L39_004DD520 (src/levels/39_multiplayer_menu/L39_004DD520.c, GPL-3.0), the same code in both games. */


void func_L00_0051F0D0(s32, s32, s32, s32, s32);
s32 func_L00_0051F270(s32, s32, s32 *, s32, s32, s32, s32);

s32 func_L00_00519820(s32 arg0, s32 *arg1, s32 arg2, s32 arg3, s32 arg4, s32 *arg5) {
    s32 out;
    s32 ret;

    if (!(arg5[5] & 0x100)) {
        arg5[5] |= 0x100;
        func_L00_0051F0D0(arg5[3], arg5[2], arg5[1], 0, 0);
    }
    ret = func_L00_0051F270(arg5[3], arg0, &out, arg2, arg3, arg4, 0);
    if (arg1 != 0) {
        *arg1 = out;
    }
    return ret ? 0 : out;
}
