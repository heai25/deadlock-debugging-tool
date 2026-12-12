/* cflags: @ee29 -O2 -G8 -fno-strict-aliasing */
#include "common.h"
/* Ported from rac3-decomp's func_L39_00666F88 (src/levels/shared/L39_00666F88.c, GPL-3.0), the same code in both games. */


extern s32 D_00220E40;
extern char D_00345CC0[];
char *func_0053E008(s32 a0) {
    char *r = 0;
    if (a0 < D_00220E40) r = D_00345CC0 + a0 * 832;
    return r;
}
