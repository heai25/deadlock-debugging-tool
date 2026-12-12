/* cflags: @ee29 -O2 -G8 -fno-strict-aliasing */
#include "common.h"
/* Ported from rac3-decomp's func_L39_004E5058 (src/levels/39_multiplayer_menu/L39_004E5058.c, GPL-3.0), the same code in both games. */


typedef struct S_004E5058 {
    char _p0[8];
    s32 (*f8)(struct S_004E5058 *, s32, s32 *);
} S_004E5058;

s32 func_L00_00521358(S_004E5058 *arg0, s32 arg1) {
    if (arg0 == 0 || arg0->f8 == 0) {
        return 0;
    }
    return arg0->f8(arg0, 0x10, &arg1);
}
