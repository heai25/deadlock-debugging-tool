#include "common.h"
/* Ported from rac3-decomp's func_003E9358 (src/frontbin/3E73A0.c, GPL-3.0), the same code in both games. */


extern s32 func_004A15A8();
extern s32 func_005052D0(s32, f32, f32);
extern s32 func_005063C0(s32, s32);
extern s32 func_00506978(s32, f32, f32);
extern s32 func_005062D0(s32, s32);
extern s32 func_00505B40(s32, f32);
s32 func_00507B10(s32 a, s32 b, s32 c, f32 x, f32 y, f32 z, f32 w, f32 u) {
    s32 f = func_004A15A8(a);
    s32 ok = func_005052D0(a, x, y) != 0;
    s32 t;
    if (!f) ok = 0;
    t = func_005063C0(a, c) != 0;
    ok = ok & t;
    t = func_00506978(a, z, w) != 0;
    ok = ok & t;
    t = func_005062D0(a, b) != 0;
    ok = ok & t;
    t = func_00505B40(a, u) != 0;
    return ok & t;
}
