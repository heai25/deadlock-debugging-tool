/* cflags: @ee29 -O2 -G8 -fno-strict-aliasing */
#include "common.h"
/* Ported from rac3-decomp's func_L39_004C3278 (src/levels/39_multiplayer_menu/L39_004C3278.c, GPL-3.0), the same code in both games. */


s32 func_L00_004FF5C8();
s32 func_L00_005011F8(void);
s32 func_L00_00508AA8(void);
s32 func_L00_005173D8();
s32 func_L00_00517960();
s32 func_L00_00521228(s32);
void *func_L00_00526070(s32);

s32 func_L00_004FF578(void) {
    func_L00_005011F8();
    func_L00_004FF5C8();
    func_L00_00517960();
    func_L00_005173D8();
    func_L00_00521228(func_L00_00526070(0));
    func_L00_00508AA8();
    return 1;
}
