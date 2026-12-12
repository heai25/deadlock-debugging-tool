/* cflags: @ee29 -O2 -G8 -fno-strict-aliasing */
#include "common.h"
/* Ported from rac3-decomp's func_L39_004DC160 (src/levels/39_multiplayer_menu/L39_004DB660.c, GPL-3.0), the same code in both games. */


s32 func_L00_00521390(void);
void func_L00_00521290(s32, s32, s32);

s32 func_L00_00518460(void *arg0, s32 *arg1) {
    func_L00_00521290(func_L00_00521390(), arg1[1], arg1[0]);
    return 0;
}
