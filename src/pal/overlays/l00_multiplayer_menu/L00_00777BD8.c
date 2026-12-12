#include "common.h"
/* Ported from rac3-decomp's func_L39_006D6F80 (src/levels/39_multiplayer_menu/L39_006D5208.c, GPL-3.0), the same code in both games. */


extern s32 func_L00_00782528(s32, s32, s32, s32);
static __inline__ u32 align_006D6F80(u32 x, u32 n) {
    u32 r = x % n;
    if (r != 0) {
        x += n - r;
    }
    return x;
}
s32 func_L00_00777BD8(s32 arg0, s32 arg1) {
    u32 p = align_006D6F80(arg0 + 0x28, 4);
    p += func_L00_00782528(p, arg1, 0x64, 4);
    p = align_006D6F80(p, 4);
    p += arg1 * 4;
    return p - arg0;
}
