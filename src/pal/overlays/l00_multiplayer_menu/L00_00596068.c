#include "common.h"
/* Ported from rac3-decomp's func_L01_003F1188 (src/levels/shared/L01_003EB9C8.c, GPL-3.0), the same code in both games. */


extern u8 D_L00_00222180[];
extern u8 D_L00_00488544[];
extern void func_00453E48(void *, s32);
void func_L00_00596068(void) {
    s32 size = D_L00_00222180 - D_L00_00488544;
    if ((size & 0xF) == 0 && ((u32)D_L00_00488544 & 0xF) == 0) {
        func_00453E48(D_L00_00488544, size);
    } else {
        s32 i;
        for (i = 0; i < D_L00_00222180 - D_L00_00488544; i++) {
            D_L00_00488544[i] = 0;
        }
    }
}
