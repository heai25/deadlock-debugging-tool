/* cflags: @ee29 -O2 -G8 -fno-strict-aliasing */
#include "common.h"
/* Ported from rac3-decomp's func_L39_005181D8 (src/levels/39_multiplayer_menu/L39_005181D8.c, GPL-3.0), the same code in both games. */


void func_L00_005544E8(void *arg0, void *arg1) {
    void *temp_v1;

    temp_v1 = *(void **)((u8 *)arg0 + 0x18);
    *(void **)((u8 *)arg1 + 0x18) = temp_v1;
    if (temp_v1 != 0) {
        *(u8 *)((u8 *)temp_v1 + 0x16) = (u8) ((*(u8 *)((u8 *)temp_v1 + 0x16)) | 8);
    }
    *(void **)((u8 *)arg1 + 0x1C) = (void *) (*(void **)((u8 *)arg0 + 0x1C));
    *(void **)((u8 *)arg0 + 0x1C) = arg1;
}
