/* cflags: @ee29 -O2 -G8 -fno-strict-aliasing */
#include "common.h"
/* Ported from rac3-decomp's func_L39_00505E28 (src/levels/39_multiplayer_menu/L39_00505C60.c, GPL-3.0), the same code in both games. */


typedef s32 (*Fn_00505E28)(void *);

typedef struct {
    u8 _p0[0x10];
    Fn_00505E28 f10;
} M_00505E28;

typedef struct {
    u8 _p0[8];
    M_00505E28 *f8;
} S_00505E28;

s32 func_L00_00542138(void *arg0) {
    M_00505E28 *m = ((S_00505E28 *)arg0)->f8;

    if (m == 0) {
        return 0;
    }
    if (m->f10 != 0) {
        return m->f10(arg0);
    }
    return 1;
}
