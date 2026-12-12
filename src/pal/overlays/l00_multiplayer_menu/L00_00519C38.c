/* cflags: @ee29 -O2 -G8 -fno-strict-aliasing */
#include "common.h"
/* Ported from rac3-decomp's func_L39_004DD938 (src/levels/39_multiplayer_menu/L39_004DD858.c, GPL-3.0), the same code in both games. */


s32 func_L00_00519C38(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5) {
    s32 (*f)(s32, s32, s32, s32, s32, s32) = *(s32 (**)(s32, s32, s32, s32, s32, s32))((char *)func_L00_00517D08() + 0x30);

    if (f == 0) {
        func_L00_004F89C8(0xA, 0x69, 0xE, 0, 0);
        return -1;
    }
    return f(arg0, arg1, arg2, arg3, arg4, arg5);
}
