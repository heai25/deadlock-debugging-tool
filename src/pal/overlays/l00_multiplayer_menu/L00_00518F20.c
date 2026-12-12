/* cflags: @ee29 -O2 -G8 -fno-strict-aliasing */
#include "common.h"
/* Ported from rac3-decomp's func_L39_004DCC20 (src/levels/39_multiplayer_menu/L39_004DB660.c, GPL-3.0), the same code in both games. */


extern s32 func_L00_00521390(void);
extern void func_L00_00521308(s32);

s32 func_L00_00518F20(void) {
    func_L00_00521308(func_L00_00521390());
    return 0;
}
