/* cflags: @ee29 -O2 -G8 -fno-strict-aliasing */
#include "common.h"
/* Ported from rac3-decomp's func_L39_00517828 (src/levels/39_multiplayer_menu/L39_00517828.c, GPL-3.0), the same code in both games. */


void func_L00_00553B38(u8 *arg0, u32 arg1, u32 arg2, u32 arg3) {
    u32 bits = (arg1 & 0xC0) | (arg3 & 0x2F);
    arg0[0x14] = bits;
    arg0[0x16] |= 8;
    if ((arg1 & 0xC0) == 0) {
        if ((u32)(arg2 - 0x10) < 2) {
            arg0[0x14] = bits | 0x20;
        }
    }
    *(u32 *)(arg0 + 0x10) = arg2;
}
