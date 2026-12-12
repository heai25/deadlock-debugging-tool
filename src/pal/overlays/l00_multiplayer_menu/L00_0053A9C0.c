/* cflags: @ee29 -O2 -G8 -fno-strict-aliasing */
#include "common.h"
/* Ported from rac3-decomp's func_L39_004FE6B0 (src/levels/39_multiplayer_menu/L39_004FE1C8.c, GPL-3.0), the same code in both games. */


typedef struct S_004FE6B0 {
    s32 f0;
    s32 f4;
    s32 f8;
    s32 fC;
} S_004FE6B0;
extern s32 func_L00_0053A638(s32, s32, s32, s32);

s32 func_L00_0053A9C0(S_004FE6B0 *a0)
{
    s32 i = 0;

    while (a0[i].f0 != 0) {
        func_L00_0053A638(a0[i].f0, a0[i].f4, a0[i].f8, a0[i].fC);
        i++;
    }
    return 0;
}
