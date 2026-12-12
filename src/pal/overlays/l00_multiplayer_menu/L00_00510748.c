#include "common.h"
/* Ported from rac3-decomp's func_L39_004D4448 (src/levels/39_multiplayer_menu/L39_004D4448.c, GPL-3.0), the same code in both games. */


void func_L00_00510748(s32 *arg0, void *arg1) {
    *arg0 = ((*(u8 *)arg1) << 0x18) | (*(u8 *)((u8 *)arg1 + 3)) | (((*(u8 *)((u8 *)arg1 + 2)) << 8) | ((*(u8 *)((u8 *)arg1 + 1)) << 0x10));
}
