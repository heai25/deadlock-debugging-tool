#include "common.h"
/* Ported from rac3-decomp's func_003B1108 (src/frontbin/3B0FF0.c, GPL-3.0), the same code in both games. */


typedef struct { u8 p0[8]; u32 f8; s32 fC; } O_ABB60_003B1108;
extern s32 D_00221FD8;
extern s32 func_004F18B0();
s32 func_004F17E0(s32 unused, O_ABB60_003B1108 *obj, u8 *buf) {
    s32 v[4];
    s32 a0, a1, a2, a3;
    s32 t, q, q2, w, res;
    u32 p, end;
    t = *(s32 *)(buf + 0x50008);
    p = obj->f8 + 4;
    end = (u32)buf + t;
    p = (p >= end) ? p - t : p;
    q = obj->fC - 4;
    w = end - p;
    w = (q < w) ? q : w;
    q2 = q - w;
    func_004F08E0(D_00221FD8, v, &v[1], &v[2], &v[3]);
    a1 = v[1];
    a0 = v[0];
    a2 = v[2];
    a3 = v[3];
    res = func_004F18B0(a0, a1, a2, a3, p, w, buf, q2);
    func_004F09B0(D_00221FD8, res);
    return res > 0;
}
