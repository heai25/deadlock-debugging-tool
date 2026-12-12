#include "common.h"
/* Ported from rac3-decomp's func_L01_00412A98 (src/levels/shared/L01_004129E0.c, GPL-3.0), the same code in both games. */


extern void func_00455288(f32, f32, f32, f32, s32, s32, s32, s32, s32, unsigned long, f32, f32);

void func_00457C90(s32 a0, s32 a1, s32 a2, s32 a3, s32 a4, f32 p) {
    func_00455288((f32)a0, (f32)a1, p, p, a2, a3, a4, 1, 0, 0x80000000, 0.0f, 0.0f);
}
