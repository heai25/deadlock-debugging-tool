/* cflags: @ee29 -O2 -G8 -fno-strict-aliasing */
#include "common.h"
/* Ported from rac3-decomp's func_L39_004F18C0 (src/levels/39_multiplayer_menu/L39_004F1800.c, GPL-3.0), the same code in both games. */


extern s32 func_L00_0052FFA8(s32);

typedef struct S_004F18C0 { s32 f0; s32 *f4; } S_004F18C0;

s32 func_L00_0052DBC0(S_004F18C0 *p) {
    if (p == 0 || p->f4 == 0) {
        return 0;
    }
    return func_L00_0052FFA8(p->f4[6]);
}
