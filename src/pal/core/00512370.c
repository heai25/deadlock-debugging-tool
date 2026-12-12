#include "common.h"
/* Ported from rac3-decomp's func_L39_0061D780 (src/levels/shared/L39_0061D1D8.c, GPL-3.0), the same code in both games. */


extern s32 func_005123A0(void *a0);
u32 func_00512370(void) {
    s32 *p = ((s32 * (*)(void))func_005123A0)();
    if (p) return *p;
    return 0xFFFFFFFF;
}
