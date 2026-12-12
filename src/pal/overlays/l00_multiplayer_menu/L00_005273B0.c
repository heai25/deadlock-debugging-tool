#include "common.h"
/* Ported from rac3-decomp's func_L39_004EB0B0 (src/levels/39_multiplayer_menu/L39_004EB0B0.c, GPL-3.0), the same code in both games. */


typedef struct {
    s32 pad0;
    u8 *f4;
} S1_004EB0B0;

typedef struct {
    u8 pad0[0x30];
    s32 f30;
    u8 pad34[8];
    S1_004EB0B0 *f3C;
    s32 f40;
    s32 f44;
} S_004EB0B0;

extern s32 func_L00_00506480(void *, s32);

void func_L00_005273B0(S_004EB0B0 *a0, s32 a1, s32 a2) {
    if (a0->f30 == a1) {
        *a0->f3C->f4 = 1;
        a0->f40 = 1;
        a0->f30 = a2;
        a0->f44 = 0;
    }
    func_L00_00506480(a0, 0x14);
}
