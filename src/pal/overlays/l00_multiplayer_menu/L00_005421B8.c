/* cflags: @ee29 -O2 -G8 -fno-strict-aliasing */
#include "common.h"
/* Ported from rac3-decomp's func_L39_00505EA8 (src/levels/39_multiplayer_menu/L39_00505C60.c, GPL-3.0), the same code in both games. */


typedef s32 (*Fn_00505EA8)(void *, s32, void *, void *);

s32 func_L00_005421B8(void *arg0, s32 arg1, void *arg2, void *arg3) {
    void *p = *(void **)((u8 *)arg0 + 8);
    Fn_00505EA8 fn;

    if (p == 0 || (fn = *(Fn_00505EA8 *)((u8 *)p + 0x18)) == 0 || *(s32 *)((u8 *)arg0 + 4) != 0) {
        return 0;
    }
    return fn(arg0, arg1, arg2, arg3);
}
