/* cflags: @ee29 -O2 -G8 -fno-strict-aliasing */
#include "common.h"
/* Ported from rac3-decomp's func_L39_004DD858 (src/levels/39_multiplayer_menu/L39_004DD858.c, GPL-3.0), the same code in both games. */


void func_L00_004F89C8(s32, s32, s32, s32, s32);
void *func_L00_00517D08(void);
s32 func_L00_00519B58(s32 arg0) {
    s32 (*fn)(s32) = *(s32 (**)(s32))((u8 *)func_L00_00517D08() + 0x28);
    if (fn == 0) {
        func_L00_004F89C8(0xA, 0x6B, 0xE, 0, 0);
        return -1;
    }
    return fn(arg0);
}
