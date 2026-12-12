/* cflags: @ee29 -O2 -G8 -fno-strict-aliasing */
#include "common.h"
/* Ported from rac3-decomp's func_L39_004DB558 (src/levels/39_multiplayer_menu/L39_004DB168.c, GPL-3.0), the same code in both games. */


typedef struct {
    s32 f0;
    s32 f4;
    s32 f8;
    s32 fC;
    s32 f10;
} S_004DB558_a;

typedef struct {
    u32 f0;
    s32 f4;
    s32 f8;
} S_004DB558_b;

typedef struct {
    s32 f0;
    S_004DB558_a *f4;
    S_004DB558_b *f8;
} S_004DB558;

typedef struct {
    s32 f0;
    s32 f4;
    s64 f8;
    s32 f10;
} S_004DB558_out;

s32 func_L00_00517858(S_004DB558 *p, S_004DB558_out *a, S_004DB558_out *b) {
    s32 r = 0;
    if (a != 0) {
        a->f0 = 6;
        r = 1;
        a->f10 = p->f4->f10;
        a->f8 = p->f4->fC;
    }
    if (b != 0) {
        r = 1;
        b->f0 = p->f8->f4;
        b->f10 = p->f8->f8;
        b->f8 = p->f8->f0;
    }
    return r;
}
