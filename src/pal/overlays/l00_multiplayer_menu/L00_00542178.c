/* cflags: @ee29 -O2 -G8 -fno-strict-aliasing */
#include "common.h"
/* Ported from rac3-decomp's func_L39_00505E68 (src/levels/39_multiplayer_menu/L39_00505C60.c, GPL-3.0), the same code in both games. */


typedef s32 (*Fn_00505E68)(void *);

s32 func_L00_00542178(void *arg0) {
    void *p = *(void **)((u8 *)arg0 + 8);
    Fn_00505E68 fn;

    if (p == 0) {
        return -1;
    }
    fn = *(Fn_00505E68 *)((u8 *)p + 0x14);
    if (fn != 0) {
        return fn(arg0);
    }
    return 1;
}
