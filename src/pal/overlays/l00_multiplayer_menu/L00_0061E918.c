#include "common.h"
/* Ported from rac3-decomp's func_L01_004756D0 (src/levels/shared/L01_00472C98.c, GPL-3.0), the same code in both games. */


extern s32 func_00453D20(void *p);
extern void func_004915B0(u8 *);
extern s32 func_00454480(s32, s32, f32);
extern f32 D_L00_0021EE7C;

void func_L00_0061E918(u8 *a0) {
    if (((s32 (*)(u8 *))func_00453D20)(a0 + 10) != 0 || *(f32 *)(a0 + 12) < D_L00_0021EE7C * 210000.0f) {
        func_004915B0(a0);
    } else {
        u8 *p = a0 + 32;
        *(s32 *)(a0 + 4) = func_00454480(*(s32 *)(p + 8), *(s32 *)(p + 4),
                                         (f32)*(s16 *)(a0 + 10) * *(f32 *)(p + 12));
        *(f32 *)(a0 + 12) = *(f32 *)(a0 + 12) + *(f32 *)(a0 + 32);
    }
}
