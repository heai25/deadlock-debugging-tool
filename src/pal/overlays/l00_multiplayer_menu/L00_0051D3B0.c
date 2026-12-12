/* cflags: @ee29 -O2 -G8 -fno-strict-aliasing */
#include "common.h"
/* Ported from rac3-decomp's func_L39_004E10B0 (src/levels/39_multiplayer_menu/L39_004E0F28.c, GPL-3.0), the same code in both games. */


extern void *func_L00_004FB1D8(s32);

typedef struct S_004E10B0 {
    s32 f0;
    s32 f4;
    s32 f8;
    s32 fC;
    s32 f10;
    s32 f14;
} S_004E10B0;

S_004E10B0 *func_L00_0051D3B0(void) {
    S_004E10B0 *p = func_L00_004FB1D8(sizeof(S_004E10B0));

    if (p == 0) {
        func_L00_004F89C8(6, 0x6B, 0x21, 0, 0);
        return 0;
    }
    p->f0 = 0;
    p->f8 = 1;
    p->fC = 0;
    p->f10 = 1;
    p->f14 = 0;
    return p;
}
