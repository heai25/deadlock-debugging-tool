#include "common.h"
/* Ported from rac3-decomp's func_L01_00448CC0 (src/levels/shared/L01_00448CC0.c, GPL-3.0), the same code in both games. */


u32 func_00476D30(f32 r, f32 g, f32 b, f32 a) {
    u32 gv = ((s32)(g * 255.0f) & 0xff) << 8;
    return ((s32)(r * 255.0f) & 0xff) | gv | (((s32)(b * 255.0f) & 0xff) << 16) | (((s32)(a * 255.0f) & 0xff) << 24);
}
