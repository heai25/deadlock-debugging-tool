/* cflags: @ee29 -O2 -G8 -fno-strict-aliasing */
#include "common.h"
/* Ported from rac3-decomp's func_L39_004E0ED0 (src/levels/39_multiplayer_menu/L39_004E0ED0.c, GPL-3.0), the same code in both games. */


s32 func_L00_00519B58(s32);
s32 func_L00_005268A8(s32);

s32 func_L00_0051D1D0(void *arg0) {
    s32 temp_v1;

    if (arg0 != 0) {
        temp_v1 = (*(s32 *)arg0);
        if (temp_v1 == 6) {
            return func_L00_005268A8((*(s32 *)((u8 *)arg0 + 0xC)));
        }
        if (temp_v1 == 0x74) {
            return func_L00_00519B58((*(s32 *)((u8 *)arg0 + 0xC)));
        }
        return 0;
    }
    return 0;
}
