#include "common.h"
/* Ported from rac3-decomp's func_L39_0066DCC8 (src/levels/shared/L39_0066DA90.c, GPL-3.0), the same code in both games. */


extern u32 *func_0053DCD0(s32, s32, s32, s32);
extern s32 func_005123A0(s32);
s32 func_L01_006BA588(s32 x, s32 a, s32 b, s32 c) {
    s32 p = func_005123A0(x);
    s32 r;
    if (p == 0) {
        r = 0;
    } else {
        r = ((s32 (*)(s32, s32, s32, s32))func_0053DCD0)(p, a, b, c);
    }
    return r;
}
