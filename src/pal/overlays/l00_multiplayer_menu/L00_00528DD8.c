/* cflags: @ee29 -O2 -G8 -fno-strict-aliasing */
#include "common.h"
/* Ported from rac3-decomp's func_L39_004ECAD8 (src/levels/39_multiplayer_menu/L39_004ECAD8.c, GPL-3.0), the same code in both games. */


extern const u16 D_L00_004AE7F8[][13];

s32 func_L00_00528DD8(s32 year, s32 month, s32 day) {
    return D_L00_004AE7F8[(year % 4 == 0 && (year % 100 != 0 || year % 400 == 0))][month] + day;
}
