/* cflags: @ee29 -O2 -G8 -fno-strict-aliasing */
#include "common.h"
/* Ported from rac3-decomp's func_L39_004F1938 (src/levels/39_multiplayer_menu/L39_004F1918.c, GPL-3.0), the same code in both games. */


extern s32 func_L00_0051CF88(u32);
extern s32 func_L00_0051D460(s32);

s32 func_L00_0052DC38(void *arg0) {
    return func_L00_0051D460(func_L00_0051CF88(**(u32 **)((u8 *)arg0 + 8)));
}
