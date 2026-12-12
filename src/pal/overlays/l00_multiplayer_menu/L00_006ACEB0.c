#include "common.h"
/* Ported from rac3-decomp's func_L39_0061C1B0 (src/levels/shared/L39_0061BED0.c, GPL-3.0), the same code in both games. */


extern s32 D_L00_002449C0[];

/* from rac4-decomp's func_L00_006A9690, renamed */
void func_L00_006ACEB0(void) {
    s32 i;
    for (i = 0xFF; i >= 0; i--) {
        D_L00_002449C0[i] = 0;
    }
}
