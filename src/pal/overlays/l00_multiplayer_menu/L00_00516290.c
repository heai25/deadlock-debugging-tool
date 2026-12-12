/* cflags: @ee29 -O2 -G8 -fno-strict-aliasing */
#include "common.h"
/* Ported from rac3-decomp's func_L39_004D9F90 (src/levels/39_multiplayer_menu/L39_004D9CA0.c, GPL-3.0), the same code in both games. */


extern void func_L00_004FB228(void *);

typedef struct S20_004D9F90 {
    u8 pad0[0x8];
    void *f8;
    u8 padC[0x14 - 0xC];
    void *f14;
} S20_004D9F90;

typedef struct S_004D9F90 {
    u8 pad0[0xC];
    s32 fC;
    u8 pad10[0x14 - 0x10];
    s32 f14;
    u8 pad18[0x20 - 0x18];
    S20_004D9F90 *f20;
} S_004D9F90;

s32 func_L00_00516290(S_004D9F90 *s) {
    S20_004D9F90 *t;

    if (s == 0) {
        return 0;
    }
    t = s->f20;
    if (t->f8 != 0) {
        func_L00_004FB228(t->f8);
    }
    if (t->f14 != 0) {
        func_L00_004FB228(t->f14);
    }
    func_L00_004FB228(s->f20);
    s->f20 = 0;
    s->fC = 0;
    s->f14 = 0;
    return 1;
}
