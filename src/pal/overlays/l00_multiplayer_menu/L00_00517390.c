/* cflags: @ee29 -O2 -G8 -fno-strict-aliasing */
#include "common.h"
/* Ported from rac3-decomp's func_L39_004DB090 (src/levels/39_multiplayer_menu/L39_004DB040.c, GPL-3.0), the same code in both games. */


s32 func_L00_004F7740(void *arg0);
void func_L00_004F76F0(void *arg0, s32 arg1);

void func_L00_00517390(void *arg0) {
    func_L00_004F76F0(arg0, func_L00_004F7740(*(void **)((u8 *)arg0 + 0x24)));
    *(s32 *)((u8 *)arg0 + 0x18) = *(s32 *)(*(u8 **)((u8 *)arg0 + 0x24) + 0x18);
}
