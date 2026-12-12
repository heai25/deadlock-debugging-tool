/* cflags: @ee29 -O2 -G8 -fno-strict-aliasing */
#include "common.h"
/* Ported from rac3-decomp's func_L39_00519408 (src/levels/39_multiplayer_menu/L39_005193C0.c, GPL-3.0), the same code in both games. */


typedef struct S_00519408 { char _p0[4]; s32 f4; } S_00519408;
extern s32 func_L00_005669A8(s32);
void func_L00_00567200(s32 *arg0, S_00519408 *arg1) {
    *arg0 = func_L00_005669A8(arg1->f4);
}
