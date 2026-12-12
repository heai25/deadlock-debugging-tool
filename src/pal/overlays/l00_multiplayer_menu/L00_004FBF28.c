/* cflags: @ee29 -O2 -G8 -fno-strict-aliasing */
#include "common.h"
/* Ported from rac3-decomp's func_L39_004BFC28 (src/levels/39_multiplayer_menu/L39_004BF3A0.c, GPL-3.0), the same code in both games. */


typedef struct S_004BFC28 { u8 pad0[8]; long v; } S_004BFC28;
s32 func_L00_004FBF28(S_004BFC28 *s, u8 *out) {
    long v;
    if (out) {
        v = s->v;
        out[0] = v >> 16;
        out[1] = v >> 8;
        out[2] = v;
    }
    return 3;
}
