/* cflags: @ee29 -O2 -G8 -fno-strict-aliasing */
#include "common.h"
/* Ported from rac3-decomp's func_L39_004DEA00 (src/levels/39_multiplayer_menu/L39_004DEA00.c, GPL-3.0), the same code in both games. */


extern void *func_L00_00541368(void *);
extern void *func_L00_0051CE10(void *);
extern void *func_L00_0051CEC8(void *);
extern s32 func_L00_0051C790(void *, s32, void *);
s32 func_L00_0051AD00(void *a0)
{
    void *r = func_L00_00541368(a0);
    if (func_L00_0051C790(func_L00_0051CE10(r), 2, a0) == 0) {
        return 0;
    }
    return func_L00_0051C790(func_L00_0051CEC8(r), 2, a0);
}
