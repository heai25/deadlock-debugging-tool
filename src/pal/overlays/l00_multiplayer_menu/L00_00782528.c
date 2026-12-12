#include "common.h"
/* Ported from rac3-decomp's func_L39_006E16A0 (src/levels/39_multiplayer_menu/L39_006E0D90.c, GPL-3.0), the same code in both games. */


s32 func_L00_00782528(s32 arg0, s32 arg1, s32 arg2, s32 arg3) {
    s32 temp_s0;
    s32 temp_v0;

    temp_v0 = func_L00_007823C0(arg2, 4);
    temp_s0 = func_L00_007823C0(temp_v0 + 4, arg3);
    temp_v0 = func_L00_007823C0(arg0 + 0x20, arg3);
    return temp_v0 + temp_s0 * arg1 - arg0;
}
