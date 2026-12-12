/* cflags: @ee29 -O2 -G8 -fno-strict-aliasing */
#include "common.h"
/* Ported from rac3-decomp's func_L39_004DBB50 (src/levels/39_multiplayer_menu/L39_004DB660.c, GPL-3.0), the same code in both games. */


extern s32 func_L00_00521390(void);
extern s32 func_L00_00520BA8(s32, s32, s32, s32, s32, s32, s32);
extern void *func_L00_0051E740(void);
extern s32 func_L00_0051F0D0(void *, s32, s32, s32, s32);

s32 func_L00_00517E50(void *a0, s32 a1) {
    s32 ret = 0;

    if (a1 == 0) {
        ret = 0x2721;
    } else if (*(void **)((char *)a0 + 0x1C) == 0) {
        ret = 0x2722;
    } else {
        func_L00_00520BA8(a1, 1, 2, 0, func_L00_00521390(), 0, 0);
        func_L00_0051F0D0(*(void **)((char *)a0 + 0x1C), (s32)func_L00_0051E740(), a1, 0, 0);
    }
    return ret;
}
