/* cflags: @ee29 -O2 -G8 -fno-strict-aliasing */
#include "common.h"
/* Ported from rac3-decomp's func_L39_004FB9A0 (src/levels/39_multiplayer_menu/L39_004FB668.c, GPL-3.0), the same code in both games. */


typedef struct { u8 pad0[0xC]; s32 fC; } S_004FB9A0;
extern s32 func_L00_00538C70(S_004FB9A0 *, S_004FB9A0 *);
extern s32 func_L00_00537EF8(S_004FB9A0 *, S_004FB9A0 *, S_004FB9A0 *);
extern s32 func_L00_00537D88(S_004FB9A0 *, S_004FB9A0 *, S_004FB9A0 *);

s32 func_L00_00537CB0(S_004FB9A0 *arg0, S_004FB9A0 *a, S_004FB9A0 *b) {
    S_004FB9A0 *t;

    if (a->fC != b->fC) {
        if (a->fC != 0) {
            t = a;
            a = b;
            b = t;
        }
        if (func_L00_00538C70(a, b) < 0) {
            if (!func_L00_00537EF8(arg0, b, a)) {
                return 0;
            }
            arg0->fC = 1;
        } else {
            if (!func_L00_00537EF8(arg0, a, b)) {
                return 0;
            }
            arg0->fC = 0;
        }
        return 1;
    }
    if (a->fC != 0) {
        arg0->fC = 1;
    } else {
        arg0->fC = 0;
    }
    return func_L00_00537D88(arg0, a, b) != 0;
}
