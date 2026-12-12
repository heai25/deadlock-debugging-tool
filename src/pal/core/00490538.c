#include "common.h"
/* Ported from rac3-decomp's func_003A2CD8 (src/frontbin/3A1158.c, GPL-3.0), the same code in both games. */


typedef struct {
    u8 pad0[0x100];
    f32 cur[16];
    f32 prev[16];
    u8 pad180[0x20];
    s32 x1A0;
    s32 x1A4;
    s32 x1A8;
    s32 x1AC;
    s32 x1B0;
    s32 x1B4;
    s32 x1B8;
    s32 x1BC;
    s32 x1C0;
    s32 x1C4;
    s32 x1C8;
    s32 x1CC;
    s32 x1D0;
    s32 x1D4;
    s32 x1D8;
    u8 pad1DC[0x34C - 0x1DC];
    s32 idx;
    s32 count;
    s32 btn[7];
    s32 btn2[7];
    f32 an[7][16];
} Pad_3A2F98;

void func_00490538(Pad_3A2F98 *o) {
    s32 i, j, k, n;

    for (i = 0; i < o->count; i++) {
        k = (o->idx - i + 7) % 7;
        o->btn[k] = 0;
        o->btn2[k] = 0;
        for (j = 15; j >= 0; j--) o->an[k][j] = 0.0f;
    }
    o->x1B0 = 0;
    o->x1A0 = 0;
    o->x1A4 = 0;
    o->x1A8 = 0;
    o->x1D0 = 1;
    o->x1D4 = 1;
    o->x1B4 = 0;
    o->x1B8 = 0;
    o->x1C0 = 0;
    o->x1C4 = 0;
    o->x1C8 = 0;
    o->x1D8 = 0;
    for (n = 0; n < 16; n++) {
        o->cur[n] = 0.0f;
        o->prev[n] = 0.0f;
    }
}
