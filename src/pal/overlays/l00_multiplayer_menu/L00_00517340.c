/* cflags: @ee29 -O2 -G8 -fno-strict-aliasing */
#include "common.h"
/* Ported from rac3-decomp's func_L39_004DB040 (src/levels/39_multiplayer_menu/L39_004DB040.c, GPL-3.0), the same code in both games. */


s32 func_L00_00516DB0(void *arg0);

void func_L00_00517340(void *arg0) {
    s32 t;
    void *cur;
    while (arg0 != 0) {
        cur = arg0;
        t = *(s32 *)((u8 *)arg0 + 0x2C);
        arg0 = *(void **)((u8 *)arg0 + 0x24);
        func_L00_00516DB0(cur);
        if (t >= 2) {
            break;
        }
    }
}
