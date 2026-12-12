/* cflags: @ee29 -O2 -G8 -fno-strict-aliasing */
#include "common.h"
/* Ported from rac3-decomp's func_L39_004DCAE0 (src/levels/39_multiplayer_menu/L39_004DB660.c, GPL-3.0), the same code in both games. */


typedef struct S_004DCAE0 {
    char _p0[0x1C];
    void *f1C;
} S_004DCAE0;
extern s32 func_L00_0051F328(void *, s32, s32, s32);

s32 func_L00_00518DE0(S_004DCAE0 *arg0, s32 arg1, s32 arg2) {
    if (arg1 == 1) {
        return func_L00_0051F328(arg0->f1C, 0x103, 0, arg2);
    }
    return 0x2722;
}
