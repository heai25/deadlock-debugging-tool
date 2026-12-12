/* cflags: @ee29 -O2 -G8 -fno-strict-aliasing */
#include "common.h"
/* Ported from rac3-decomp's func_L39_004EA570 (src/levels/39_multiplayer_menu/L39_004EA570.c, GPL-3.0), the same code in both games. */


/* m2c3 */
s32 func_L00_00520BA8(s32, s32, s32, s32, s32, s32, s32); /* extern */

s32 func_L00_00526870(void *arg0, s32 arg1, s32 arg2, s32 arg3) {
    return func_L00_00520BA8((*(s32 *)((u8 *)(arg0) + 4)), 0x10, arg1, 0, arg2, arg3, 0x12) == 0;
}
