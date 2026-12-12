/* cflags: @ee29 -O2 -G8 -fno-strict-aliasing */
#include "common.h"
/* Ported from rac3-decomp's func_L39_005175B0 (src/levels/39_multiplayer_menu/L39_005175B0.c, GPL-3.0), the same code in both games. */


typedef struct {
    long f0;
    u8 *f8;
    u8 _pC[0xA];
    u8 f16;
    u8 f17;
} S_005175B0;

extern s32 func_L00_00553A90(void *, s32);

s32 func_L00_005538C0(S_005175B0 *p, long *out) {
    u32 n;
    u8 *src;
    u32 c;
    u32 i;
    long v;
    s32 r;

    r = func_L00_00553A90(p, 2);
    if (r != 0) {
        return r;
    }
    i = (p->f16 >> 2) & 1;
    n = (s32)p->f0;
    if (n == 0) {
        *out = 0;
        return 0;
    }
    if (n > 8) {
        return 9;
    }
    src = p->f8;
    if (i) {
        c = p->f17;
    } else {
        c = *src++;
    }
    v = (c & 0x80) ? -0x100 : 0;
    v |= c;
    for (i = 1; i < n; i++) {
        v = *src++ | (v << 8);
    }
    *out = v;
    return 0;
}
