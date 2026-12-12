#include "common.h"
/* Ported from rac3-decomp's func_L39_0055DBE8 (src/levels/shared/L39_0055D7F8.c, GPL-3.0), the same code in both games. */


extern s32 func_L01_006BA588(s32 a0, s32 a1, s32 a2, s32 a3);
extern void func_0053DE58(s32 a0, void *a1, s32 a2);
void func_L01_00427A28(s32 a0, s32 a1) {
    s32 x;
    s32 r = func_L01_006BA588(a0, 0, 0, 250);
    x = a1;
    func_0053DE58(r, &x, 4);
}
